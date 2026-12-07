/*
 * Copyright (c) 2025 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef _CLOUD_CONFIGURATION_H_
#define _CLOUD_CONFIGURATION_H_

#include <stdint.h>
#include <stddef.h>

#include "cloud.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Types of sections of the shadow document to poll for.
 */
enum shadow_poll_type {
	/** Request the delta section (difference between reported and desired states) */
	SHADOW_POLL_DELTA,
	/** Request the desired section (target configuration from cloud) */
	SHADOW_POLL_DESIRED,
};

/**
 * @brief Poll the device shadow for configuration updates.
 *
 * Requests the desired or delta section of the device shadow from nRF Cloud.
 * The response is published on cloud_chan as either:
 * - CLOUD_SHADOW_RESPONSE_DESIRED or CLOUD_SHADOW_RESPONSE_EMPTY_DESIRED (for desired section)
 * - CLOUD_SHADOW_RESPONSE_DELTA or CLOUD_SHADOW_RESPONSE_EMPTY_DELTA (for delta section)
 *
 * @param type Type of shadow section to poll (SHADOW_POLL_DELTA or SHADOW_POLL_DESIRED)
 *
 * @return 0 on success, negative error code on failure
 */
int cloud_configuration_poll(enum shadow_poll_type type);

/**
 * @brief Set the reported section of the device shadow.
 *
 * Sends device configuration or command acknowledgment to the cloud's shadow
 * reported section using CBOR format.
 * @note Replaces the reported/config section with the provided buffer, all configuration fields
 * that are not included in the buffer will be removed from the shadow.
 *
 * @param buffer Pointer to CBOR-encoded payload buffer
 * @param buffer_len Length of the payload data in bytes
 *
 * @return 0 on success, negative error code on failure
 */
int cloud_configuration_reported_set(const uint8_t *buffer, size_t buffer_len);

/**
 * @brief Update the reported section of the device shadow.
 *
 * Sends device configuration or command acknowledgment to the cloud's shadow
 * reported section using CBOR format.
 *
 * @param buffer Pointer to CBOR-encoded payload buffer
 * @param buffer_len Length of the payload data in bytes
 *
 * @return 0 on success, negative error code on failure
 */
int cloud_configuration_reported_update(const uint8_t *buffer, size_t buffer_len);

/**
 * @brief Store a shadow report so that it is sent by cloud_configuration_report_send_cached().
 *
 * Handles CLOUD_SHADOW_SET_REPORTED_CONFIG, CLOUD_SHADOW_UPDATE_REPORTED_CONFIG and
 * CLOUD_SHADOW_UPDATE_REPORTED_DEVICE. Other message types are ignored.
 * Only the latest report of each type is kept. A CLOUD_SHADOW_SET_REPORTED_CONFIG report holds
 * the full configuration and replaces a stored CLOUD_SHADOW_UPDATE_REPORTED_CONFIG report.
 *
 * @param msg Cloud message with the shadow report request
 */
void cloud_configuration_report_cache(const struct cloud_msg *msg);

/**
 * @brief Send the shadow reports stored with cloud_configuration_report_cache().
 *
 * Reports are sent in this order: device info, full configuration, delta configuration.
 * A report is removed once the cloud has acknowledged it. A configuration report with an
 * invalid payload is removed without being sent. If a report fails to send, it stays stored
 * together with the reports after it, and the function returns.
 *
 * @return 0 if all stored reports were sent or none were stored, negative error code on failure
 */
int cloud_configuration_report_send_cached(void);

#ifdef __cplusplus
}
#endif

#endif /* _CLOUD_CONFIGURATION_H_ */
