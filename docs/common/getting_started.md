# Getting started

This guide walks you through getting the Asset Tracker Template running end-to-end on supported hardware. It covers the following tasks:

- Setting up the development environment.
- Building the application.
- Flashing the application to the device.
- Connecting the device to [nRF Cloud](https://nrfcloud.com).

You have two options for setting up the project, depending on your preferred development environment:

- **Option 1** (recommended): Using Visual Studio Code and the [nRF Connect for VS Code](https://docs.nordicsemi.com/bundle/nrf-connect-vscode/page/index.html) extension.
- **Option 2**: Using the command line and nRF Util.

For pre-built binaries that do not need a build environment, see the latest tag and the [Release artifacts](release.md) documentation.

## Option 1: nRF Connect for VS Code (recommended)

> [!NOTE]
> If the **nRF Connect** icon is not visible in the activity bar, the workspace might not
> be trusted. VS Code disables extensions in untrusted workspaces. To trust the workspace, select
> **Manage** (gear icon) > **Manage Workspace Trust**, or run the **Workspaces: Manage Workspace
> Trust** command, and select **Trust**.

1. Open the **nRF Connect** extension panel from the VS Code activity bar.

1. Under the **Welcome** section of the extension panel, select **Create a new application**:

    ![nRF Connect extension panel with Create a new application](../images/create_new_app.png)

1. In the application picker, select the **Browse nRF Connect SDK add-on Index** option and search for **Asset Tracker Template**:

    ![Asset Tracker Template add-on](../images/addon_att.png)

1. After the project is created, it is listed under **Applications** in the extension panel. Before building, install cbor2 version 5.9.0 in the toolchain. The nRF Connect SDK v3.5.0-preview6 toolchain ships cbor2 version 6, which the zcbor code generator cannot use, so the build fails without this step. Open the context menu for the **app** entry, select **Start new terminal**, and run the following command:

    ```shell
    pip install "cbor2==5.9.0"
    ```

1. To open the build configuration dialog, select **Add build configuration** under the **app** entry, or use the **Add build configuration** button under **Build**.

1. In the **Add build configuration (app)** dialog, set the **Board target**. With the **Compatible** filter selected, which is the default, only the supported build targets are listed:

    | Board        | Board target            |
    | ------------ | ----------------------- |
    | Thingy:91 X  | `thingy91x/nrf9151/ns`  |
    | nRF9151 DK   | `nrf9151dk/nrf9151/ns`  |

    Keep the other fields at their defaults and select **Generate and build** to build the application.

1. Flash the device.

    Expand the section that matches your hardware setup.

    <details markdown="1">
    <summary><strong>Thingy:91 X (with debugger) or nRF9151 DK</strong></summary>

    With an external J-Link debugger attached to the Thingy:91 X, select the **Erase and flash to board** icon next to **Flash** in the **Actions** panel.

    Do not use the simple **Flash** action. It fails with a UICR-related error.

    If prompted for which device to flash, select the ID of the debugger or the nRF9151 DK. Do not select the `THINGY91X_(serial number)` device, because it is not used with an external debugger.
    </details>

    <details markdown="1">
    <summary><strong>Thingy:91 X (no debugger)</strong></summary>

    The Thingy:91 X does not have an on-board debugger, so the default **Flash** action in the **Actions** panel does not work. Flash over the serial bootloader from a toolchain terminal instead.

    To open a toolchain terminal, open the context menu for the **app** entry under **Applications** and select **Start new terminal**. This opens a shell with all the nRF Connect SDK tools available. Then run the following command:

    ```shell
    west thingy91x-dfu
    ```

    </details>

1. After flashing, open a serial terminal at 115200 baud to view the device logs. Nordic Semiconductor recommends the [Serial Terminal app](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-Desktop), which is part of nRF Connect for Desktop. PuTTY, Tera Term, and minicom also work.

1. Follow the instructions in [Connecting](connecting.md) to connect the device to nRF Cloud.

For more information about how to use nRF Connect for VS Code, see the [nRF Connect for VS Code documentation](https://docs.nordicsemi.com/bundle/nrf-connect-vscode/page/index.html).

## Option 2: Command line

The following sections describe how to install the prerequisites, initialize the workspace, build the application, and flash the device from the command line.

### Install prerequisites

1. Install nRF Util by following the instructions in the [nRF Util documentation](https://docs.nordicsemi.com/bundle/nrfutil/page/guides/installing.html).

1. Install the SDK manager command:

    ```bash
    nrfutil install sdk-manager
    ```

1. Install the nRF Connect SDK toolchain (v3.5.0-preview6):

    ```bash
    nrfutil sdk-manager install v3.5.0-preview6
    ```

1. Install cbor2 version 5.9.0 in the toolchain. The toolchain ships cbor2 version 6, which the zcbor code generator cannot use, so the build fails without this step:

    ```bash
    nrfutil sdk-manager toolchain launch --ncs-version v3.5.0-preview6 -- pip install "cbor2==5.9.0"
    ```

### Initialize the workspace

Before initializing, start the toolchain environment:

```shell
nrfutil sdk-manager toolchain launch --ncs-version v3.5.0-preview6 --shell
```

You can also run a single command within a specific nRF Connect SDK toolchain. For example:

```shell
nrfutil sdk-manager toolchain launch --ncs-version v3.5.0-preview6 -- <your command>
```

This form is useful for running a single `west` command with a specific toolchain, for example. You can create an alias or a shell function for this command to avoid typing it in full every time.

This guide uses the `nrfutil sdk-manager toolchain launch --shell` variant to launch the toolchain environment in the shell.

To initialize the `asset-tracker-template` workspace folder, which is where west clones the firmware project and all nRF Connect SDK modules, run the following commands:

```shell
# Initialize asset-tracker-template workspace
west init -m https://github.com/nrfconnect/Asset-Tracker-Template.git --mr main asset-tracker-template

cd asset-tracker-template

# Update nRF Connect SDK modules. This may take a while.
west update
```

The template repository is now cloned into the `asset-tracker-template` folder, the west modules are downloaded, and you are ready to build the project.

### Build the application

1. Navigate to the application folder:

    ```shell
    # Assuming you are in the asset-tracker-template folder
    cd project/app
    ```

1. Build the application by passing the corresponding build target to `west build`:

    ```shell
    # Thingy:91 X
    west build -p -b thingy91x/nrf9151/ns

    # nRF9151 DK
    west build -p -b nrf9151dk/nrf9151/ns
    ```

### Flash the device

Expand the section that matches your hardware setup.

<details markdown="1">
<summary><strong>Thingy:91 X (with debugger) or nRF9151 DK</strong></summary>

With an external J-Link debugger attached to the Thingy:91 X, flash with the following command:

```shell
west flash --erase
```

The `--erase` option performs a full chip erase, including UICR, before programming. Without it, `west flash` fails with a UICR-related error when the new firmware writes different UICR contents.

By default, `west flash` after a sysbuild programs each bootloader and application image separately. That is equivalent to programming `build/merged.hex`, which combines the same images into one file. To generate the merged image and flash it in a single step, for example after changing the partition layout, use the following commands:

```shell
west ncs-mergehex --no-rebuild
west flash --erase --skip-rebuild --hex-file build/merged.hex
```

`west ncs-mergehex` combines the per-board-target `build/merged_*.hex` files from the sysbuild into `build/merged.hex`, as listed in `app/mergehex.yaml`.

Release builds publish the same merged image as `asset-tracker-template-{VERSION}-<board>-nrf91.hex`, as described in [Release artifacts](release.md).

</details>

<details markdown="1">
<summary><strong>Thingy:91 X (no debugger)</strong></summary>

The Thingy:91 X does not have an on-board debugger. Flash over the serial bootloader using one of the following alternatives.

The first alternative, which Nordic Semiconductor recommends, is `west thingy91x-dfu`. It auto-discovers the device and flashes `build/dfu_application.zip`:

```shell
west thingy91x-dfu
```

The second alternative is `nrfutil device program`, which needs the Thingy:91 X serial number. To find the serial number, run `nrfutil device list` and locate the entry with **Product: `Thingy:91 X UART`** and the **`mcuBoot`** trait:

```shell
nrfutil device list
```

```
851006699
Product         J-Link
Traits          usb, jlink, seggerUsb

THINGY91X_ED0E7655C09       <-- this is the Thingy:91 X serial number
Product         Thingy:91 X UART
Ports           /dev/tty.usbmodem142102, vcom: 0
                /dev/tty.usbmodem142105, vcom: 1
Traits          mcuBoot, modem, serialPorts, nordicUsb, usb
```

Then flash, replacing `<serial-number>` with the identifier from the previous command (for example `THINGY91X_ED0E7655C09`):

```shell
nrfutil device program --firmware build/dfu_application.zip \
    --serial-number <serial-number> --traits mcuboot \
    --x-family nrf91 --core Application
```

To reset the Thingy:91 X from the terminal without re-flashing, which is equivalent to pressing the reset button, run the following command:

```shell
west thingy91x-reset
```

</details>

The application is now built and flashed to the device. Open a serial terminal at 115200 baud to view the logs. Nordic Semiconductor recommends the [Serial Terminal app](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-for-Desktop), which is part of nRF Connect for Desktop. PuTTY, Tera Term, and minicom also work.

As the next step, continue to [Connecting](connecting.md) to onboard and provision the device on nRF Cloud.

## Testing

To test that everything works as expected, complete the following steps:

1. In a web browser, go to [nRF Cloud](https://nrfcloud.com) and log in to your account. Go to **Fleet** > **Devices**. Your device is now listed in the device overview. Select the device ID to open the device page.

1. After provisioning, the device is already connected and sending data. The **Overview** tab on the device page shows the latest information from the device, including the recent location and the last message received. Select **Inspect recent data** to view the recent device messages, such as the battery level and other sensor data.

    ![nRF Cloud device overview](../images/nrfcloud_device_overview.png)

1. Press and hold **Button 1** on the device to trigger an immediate cloud sync, which sends buffered data, polls for FOTA updates, and fetches configuration changes. On the Thingy:91 X, pressing on the top of the case pushes Button 1.

    **Note:** The device samples and sends data at configurable intervals. Between intervals, the device is in a low-power state. Pressing and holding the button forces an immediate cloud update cycle.

1. Optionally, reset the device to observe the full boot and connection sequence. Connect to the device using the serial terminal and reset the device using the following shell command:

    ```shell
    kernel reboot
    ```

1. In the serial terminal, the device boots up, connects to the network, and establishes a connection to nRF Cloud using the provisioned credentials.

    <details>

    <summary>Example log output</summary>

    ```shell

    *** Booting Asset Tracker Template v0.0.0-dev - unknown commit ***
    *** Using nRF Connect SDK v3.2.99-eb5e822d5f11 ***
    *** Using Zephyr OS v4.3.99-29bbe2f2b560 ***
    [00:00:00.526,062] <dbg> main: main: Main has started
    [00:00:00.526,123] <dbg> main: running_entry: running_entry
    [00:00:00.526,184] <dbg> main: disconnected_entry: disconnected_entry
    [00:00:00.526,214] <dbg> main: disconnected_waiting_entry: disconnected_waiting_entry
    [00:00:00.526,245] <dbg> main: waiting_entry_common: Next sample trigger in 0 seconds
    [00:00:00.526,306] <dbg> main: waiting_entry_common: Next cloud sync trigger in 600 seconds
    [00:00:00.526,733] <dbg> main: disconnected_waiting_exit: disconnected_waiting_exit
    [00:00:00.526,763] <dbg> main: disconnected_sampling_entry: disconnected_sampling_entry
    [00:00:00.527,770] <dbg> cloud: cloud_module_thread: Cloud module task started
    [00:00:00.527,832] <dbg> cloud: state_running_entry: state_running_entry
    [00:00:00.527,893] <inf> nrf_provisioning_coap: Init CoAP client
    [00:00:00.528,503] <dbg> cloud: state_disconnected_entry: state_disconnected_entry
    [00:00:00.529,205] <dbg> environmental: env_module_thread: Environmental module task started
    [00:00:00.529,510] <dbg> fota: fota_module_thread: FOTA module task started
    [00:00:00.529,571] <dbg> fota: state_running_entry: state_running_entry
    [00:00:00.530,426] <dbg> location_module: location_module_thread: Location module task started
    [00:00:00.530,700] <dbg> network: state_running_entry: state_running_entry
    [00:00:00.531,158] <dbg> power: power_module_thread: Power module task started
    [00:00:00.531,311] <dbg> storage: storage_thread: Storage module task started
    [00:00:00.531,402] <dbg> storage: state_running_entry: state_running_entry
    [00:00:00.531,433] <dbg> storage: ram_init: RAM backend initialized with 1 types, using 320 bytes of RAM
    [00:00:00.531,463] <dbg> storage: ram_init: Ring buffer BATTERY initialized with size 320, item size: 40
    [00:00:00.531,494] <dbg> storage: ram_init: RAM backend initialized with 2 types, using 320 bytes of RAM
    [00:00:00.531,524] <dbg> storage: ram_init: Ring buffer ENVIRONMENTAL initialized with size 320, item size: 40
    [00:00:00.531,555] <dbg> storage: ram_init: RAM backend initialized with 3 types, using 3904 bytes of RAM
    [00:00:00.531,585] <dbg> storage: ram_init: Ring buffer LOCATION initialized with size 3904, item size: 488
    [00:00:00.531,738] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:00.531,768] <dbg> storage: state_running_run: state_running_run
    [00:00:00.531,799] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:00.594,909] <inf> nrf_cloud_fota_common: Saved job: , type: 7, validate: 0, bl: 0x0
    [00:00:00.596,649] <dbg> fota: state_waiting_for_modem_init_entry: state_waiting_for_modem_init_entry
    [00:00:00.596,679] <dbg> fota: state_waiting_for_modem_init_entry: Waiting for modem initialization before processing pending FOTA job
    [00:00:00.795,837] <dbg> fota: state_waiting_for_modem_init_run: Modem initialized, processing pending FOTA job
    [00:00:00.795,898] <dbg> fota: state_waiting_for_poll_request_entry: state_waiting_for_poll_request_entry
    [00:00:00.825,195] <dbg> location_module: state_waiting_for_modem_init_run: Modem initialized, transitioning to running state
    [00:00:00.825,225] <dbg> location_module: state_running_entry: state_running_entry
    [00:00:00.842,224] <dbg> location_module: state_running_entry: Location library initialized
    [00:00:00.842,254] <dbg> location_module: state_location_search_inactive_entry: state_location_search_inactive_entry
    [00:00:00.919,555] <dbg> nrf_provisioning: cert_provision: Certificate already provisioned
    [00:00:00.920,349] <dbg> network: state_running_entry: Network module started
    [00:00:00.920,349] <dbg> network: state_disconnected_entry: state_disconnected_entry
    [00:00:00.920,379] <dbg> network: state_disconnected_searching_entry: state_disconnected_searching_entry
    [00:00:00.920,562] <dbg> power: state_waiting_for_modem_init_run: Modem initialized, transitioning to running state
    [00:00:00.923,980] <dbg> power: uart_enable: UART devices enabled
    [00:00:00.928,863] <dbg> power: fuel_gauge_state_is_valid: No valid fuel gauge state found (magic: 0x60878800)
    [00:00:00.928,863] <dbg> power: state_running_entry: No saved fuel gauge state found, initializing from scratch
    [00:00:05.268,859] <dbg> nrf_provisioning: lte_lc_event_handler: Connected to network
    [00:00:05.269,042] <dbg> network: lte_lc_evt_handler: PDN connection activated
    [00:00:05.269,866] <dbg> network: lte_lc_evt_handler: PSM parameters received, TAU: 7200, Active time: 6
    [00:00:05.270,355] <dbg> cloud: state_connecting_entry: state_connecting_entry
    [00:00:05.270,385] <dbg> cloud: state_connecting_attempt_entry: state_connecting_attempt_entry
    [00:00:05.270,416] <dbg> cloud: state_connecting_provisioned_entry: state_connecting_provisioned_entry
    [00:00:05.270,843] <dbg> network: state_connected_entry: state_connected_entry
    [00:00:05.393,341] <inf> cloud: Connecting to nRF Cloud CoAP with client ID: 5034474b-3731-4772-800e-0d0982488285
    [00:00:07.924,377] <inf> nrf_cloud_coap_transport: Request authorization with JWT
    [00:00:08.266,845] <inf> nrf_cloud_coap_transport: Authorization result_code: 2.01
    [00:00:08.267,150] <inf> nrf_cloud_coap_transport: Authorized
    [00:00:08.267,395] <inf> nrf_cloud_coap_transport: DTLS CID is active
    [00:00:08.985,137] <inf> cloud: nRF Cloud CoAP connection successful
    [00:00:08.985,443] <dbg> cloud: state_connected_entry: state_connected_entry
    [00:00:08.985,443] <inf> cloud: Connected to Cloud
    [00:00:08.985,534] <dbg> cloud: state_connected_ready_entry: state_connected_ready_entry
    [00:00:08.985,870] <dbg> main: connected_entry: connected_entry
    [00:00:08.986,450] <dbg> main: connected_waiting_entry: connected_waiting_entry
    [00:00:08.986,480] <dbg> main: waiting_entry_common: Next sample trigger in 0 seconds
    [00:00:08.986,541] <dbg> main: waiting_entry_common: Next cloud sync trigger in 592 seconds
    [00:00:08.986,968] <dbg> main: connected_waiting_exit: connected_waiting_exit
    [00:00:08.986,999] <dbg> main: connected_sampling_entry: connected_sampling_entry
    [00:00:08.988,006] <dbg> cloud: handle_cloud_channel_message: Poll shadow desired trigger received
    [00:00:08.988,098] <dbg> cloud: cloud_configuration_poll: Configuration: Requesting device shadow desired from cloud
    [00:00:08.989,715] <dbg> fota: state_polling_for_update_entry: state_polling_for_update_entry
    [00:00:08.989,715] <inf> nrf_cloud_fota_poll: Checking for FOTA job...
    [00:00:08.990,478] <dbg> location_module: state_location_search_inactive_run: Location search trigger received, starting location request
    [00:00:08.990,539] <dbg> location_module: state_location_search_active_entry: state_location_search_active_entry
    [00:00:08.992,095] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:08.992,126] <dbg> storage: state_running_run: state_running_run
    [00:00:08.992,156] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:08.992,309] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:08.992,340] <dbg> storage: state_running_run: state_running_run
    [00:00:08.992,492] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:08.995,452] <inf> wifi_nrf_bus: SPIM spi@b000: freq = 8 MHz
    [00:00:08.995,483] <inf> wifi_nrf_bus: SPIM spi@b000: latency = 0
    [00:00:09.293,090] <dbg> cloud: cloud_configuration_poll: Shadow desired section not present
    [00:00:09.293,426] <dbg> main: connected_run: Received empty shadow response from cloud
    [00:00:09.293,914] <dbg> main: update_shadow_reported_section: Configuration reported: sample_interval=150, storage_threshold=1
    [00:00:09.294,586] <dbg> cloud: cloud_configuration_reported_update: Configuration: Reporting config to cloud
    [00:00:10.072,174] <inf> nrf_cloud_fota_poll: No pending FOTA job
    [00:00:10.072,204] <dbg> fota: state_polling_for_update_entry: No FOTA job available
    [00:00:10.072,570] <dbg> fota: state_waiting_for_poll_request_entry: state_waiting_for_poll_request_entry
    [00:00:17.861,358] <dbg> location_module: location_event_handler: Cloud location request received from location library
    [00:00:17.861,450] <dbg> location_module: location_cloud_request_data_copy: Copying cloud request data, size of dest: 472
    [00:00:17.861,480] <dbg> location_module: copy_wifi_data: Copied 10 WiFi APs
    [00:00:17.863,830] <dbg> location_module: state_location_search_active_run: Location search cancel received, cancelling location request
    [00:00:17.863,922] <dbg> location_module: location_event_handler: Location request cancelled
    [00:00:17.864,715] <dbg> main: connected_waiting_entry: connected_waiting_entry
    [00:00:17.864,746] <dbg> main: waiting_entry_common: Next sample trigger in 141 seconds
    [00:00:17.864,807] <dbg> main: waiting_entry_common: Next cloud sync trigger in 583 seconds
    [00:00:17.864,959] <dbg> location_module: state_location_search_active_run: Location request cancelled successfully
    [00:00:17.865,081] <dbg> location_module: state_location_search_active_run: Location search done message received, going to inactive state
    [00:00:17.865,142] <dbg> location_module: state_location_search_inactive_entry: state_location_search_inactive_entry
    [00:00:17.865,386] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.865,417] <dbg> storage: state_running_run: state_running_run
    [00:00:17.865,478] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:17.865,539] <dbg> storage: ram_store: idx: 2, ring_buf: 0x20006b68, data size: 488 (488), free: 3904 bytes
    [00:00:17.865,631] <dbg> storage: ram_records_count: Counted 1 items in LOCATION ring buffer
    [00:00:17.865,661] <dbg> storage: ram_store: Stored LOCATION item, count: 1, left: 3416 bytes
    [00:00:17.865,692] <dbg> storage: ram_records_count: Counted 1 items in LOCATION ring buffer
    [00:00:17.865,753] <dbg> storage: check_and_notify_buffer_threshold: Buffer threshold limit reached for LOCATION: count=1, limit=1
    [00:00:17.866,119] <dbg> main: connected_waiting_exit: connected_waiting_exit
    [00:00:17.866,180] <dbg> main: connected_sending_entry: connected_sending_entry
    [00:00:17.870,025] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.870,056] <dbg> storage: state_running_run: state_running_run
    [00:00:17.870,086] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:17.870,178] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.870,208] <dbg> storage: state_running_run: state_running_run
    [00:00:17.870,239] <dbg> storage: handle_data_message: Handle data message for BATTERY
    [00:00:17.870,544] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.870,574] <dbg> storage: state_running_run: state_running_run
    [00:00:17.870,635] <dbg> storage: handle_data_message: Handle data message for ENVIRONMENTAL
    [00:00:17.870,758] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.870,788] <dbg> storage: state_running_run: state_running_run
    [00:00:17.870,819] <dbg> storage: handle_data_message: Handle data message for LOCATION
    [00:00:17.870,971] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.871,002] <dbg> storage: state_running_run: state_running_run
    [00:00:17.871,124] <dbg> storage: state_buffer_idle_run: state_buffer_idle_run
    [00:00:17.871,124] <dbg> storage: state_buffer_idle_run: Batch request received, switching to batch active state
    [00:00:17.871,185] <dbg> storage: state_buffer_pipe_active_entry: state_buffer_pipe_active_entry
    [00:00:17.871,215] <dbg> storage: ram_records_count: Counted 1 items in LOCATION ring buffer
    [00:00:17.871,276] <dbg> storage: ram_records_count: Counted 1 items in LOCATION ring buffer
    [00:00:17.871,368] <dbg> storage: ram_retrieve: Retrieved item in LOCATION ring buffer, size: 488 bytes, 0 items left
    [00:00:17.871,459] <dbg> storage: populate_pipe: Pipe populated for session 0x45CA: with LOCATION item (493 bytes)
    [00:00:17.871,978] <dbg> storage: start_batch_session: Started batch session (session_id 0x45CA), 1 items in batch
    [00:00:17.872,009] <dbg> storage: state_buffer_pipe_active_entry: Batch session started, session_id: 17866
    [00:00:17.872,131] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:17.872,161] <dbg> storage: state_running_run: state_running_run
    [00:00:17.872,711] <dbg> cloud: handle_cloud_channel_message: Poll shadow delta trigger received
    [00:00:17.872,802] <dbg> cloud: cloud_configuration_poll: Configuration: Requesting device shadow delta from cloud
    [00:00:17.874,389] <dbg> power: state_running_run: Battery percentage sample request received, getting battery data
    [00:00:17.874,511] <dbg> environmental: state_running_run: Environmental values sample request received, getting data
    [00:00:17.875,335] <dbg> fota: state_polling_for_update_entry: state_polling_for_update_entry
    [00:00:17.875,366] <inf> nrf_cloud_fota_poll: Checking for FOTA job...
    [00:00:17.881,103] <dbg> environmental: sample_sensors: Temperature: 24.67 C, Pressure: 100.67 Pa, Humidity: 11.70 %
    [00:00:17.881,500] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:17.881,530] <dbg> storage: state_running_run: state_running_run
    [00:00:17.881,561] <dbg> storage: handle_data_message: Handle data message for ENVIRONMENTAL
    [00:00:17.881,622] <dbg> storage: ram_store: idx: 1, ring_buf: 0x20006b7c, data size: 40 (40), free: 320 bytes
    [00:00:17.881,683] <dbg> storage: ram_records_count: Counted 1 items in ENVIRONMENTAL ring buffer
    [00:00:17.881,713] <dbg> storage: ram_store: Stored ENVIRONMENTAL item, count: 1, left: 280 bytes
    [00:00:17.881,774] <dbg> storage: ram_records_count: Counted 1 items in ENVIRONMENTAL ring buffer
    [00:00:17.881,805] <dbg> storage: check_and_notify_buffer_threshold: Buffer threshold limit reached for ENVIRONMENTAL: count=1, limit=1
    [00:00:17.882,476] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:17.882,507] <dbg> storage: state_running_run: state_running_run
    [00:00:17.884,246] <dbg> power: fuel_gauge_state_save: Saved fuel gauge state to no-init RAM (236 bytes)
    [00:00:17.884,277] <dbg> power: sample: State of charge: 99.000000
    [00:00:17.884,307] <dbg> power: sample: The battery is not charging
    [00:00:17.884,338] <dbg> power: sample: Battery voltage: 4.179000 V
    [00:00:17.884,338] <dbg> power: sample: Battery current: -0.000000 A
    [00:00:17.884,368] <dbg> power: sample: Battery temperature: 24.294037 C
    [00:00:17.884,887] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:17.884,918] <dbg> storage: state_running_run: state_running_run
    [00:00:17.884,948] <dbg> storage: handle_data_message: Handle data message for BATTERY
    [00:00:17.884,979] <dbg> storage: ram_store: idx: 0, ring_buf: 0x20006b90, data size: 40 (40), free: 320 bytes
    [00:00:17.885,009] <dbg> storage: ram_records_count: Counted 1 items in BATTERY ring buffer
    [00:00:17.885,070] <dbg> storage: ram_store: Stored BATTERY item, count: 1, left: 280 bytes
    [00:00:17.885,101] <dbg> storage: ram_records_count: Counted 1 items in BATTERY ring buffer
    [00:00:17.885,131] <dbg> storage: check_and_notify_buffer_threshold: Buffer threshold limit reached for BATTERY: count=1, limit=1
    [00:00:17.885,772] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:17.885,803] <dbg> storage: state_running_run: state_running_run
    [00:00:18.406,921] <dbg> cloud: cloud_configuration_poll: Shadow delta section not present
    [00:00:18.407,531] <dbg> cloud: handle_storage_channel_message: Storage batch available, 1 items, session_id: 0x45CA
    [00:00:18.407,592] <inf> cloud: Processing storage batch: 1 items available
    [00:00:18.407,684] <dbg> storage: storage_batch_read: Read storage item: type=4, size=488
    [00:00:18.407,714] <dbg> cloud: cloud_location_handle_message: Cloud location request received
    [00:00:18.407,745] <dbg> cloud: handle_cloud_location_request: Handling cloud location request
    [00:00:18.785,949] <inf> nrf_cloud_fota_poll: No pending FOTA job
    [00:00:18.785,980] <dbg> fota: state_polling_for_update_entry: No FOTA job available
    [00:00:18.786,346] <dbg> fota: state_waiting_for_poll_request_entry: state_waiting_for_poll_request_entry
    [00:00:19.675,415] <dbg> cloud: handle_storage_batch_available: No more data available in batch (timeout)
    [00:00:19.675,415] <dbg> cloud: handle_storage_batch_available: Processed 1/1 storage items
    [00:00:20.113,220] <dbg> main: connected_waiting_entry: connected_waiting_entry
    [00:00:20.113,281] <dbg> main: waiting_entry_common: Next sample trigger in 138 seconds
    [00:00:20.113,311] <dbg> main: waiting_entry_common: Next cloud sync trigger in 597 seconds
    [00:00:20.114,074] <dbg> storage: state_buffer_pipe_active_run: state_buffer_pipe_active_run
    [00:00:20.114,105] <dbg> storage: state_buffer_pipe_active_exit: state_buffer_pipe_active_exit
    ```

    </details>

If you experience issues, check the logs in the serial terminal for any error messages. You can find troubleshooting tips in [Tooling and troubleshooting](tooling_troubleshooting.md).
You can also open a support ticket on [DevZone](https://devzone.nordicsemi.com) for further assistance.

## Next steps

Now that you have the application running, you can explore the following areas:

- **Explore the architecture**: Understand how the modular, event-driven system works in [Architecture](architecture.md). This is a good starting point if you want to understand the design decisions and how the modules interact.
- **Configure the application**: Adjust the sampling intervals, the cloud sync frequency, the location method priorities, and other runtime behavior, as described in [Configuration](configuration.md). You can change the configuration both locally and remotely through the device shadow on nRF Cloud.
- **Modify the template**: Add new sensors, create custom modules, or add new zbus events, as described in [Modifying the template](modifying.md).
- **Perform firmware updates**: Deploy new firmware versions over the air, as described in [Firmware updates (FOTA)](fota.md). FOTA supports application, modem firmware and bootloader updates through Memfault.
- **Optimize power consumption**: Learn about the power-saving features and how to achieve the lowest power consumption for your use case in [Achieving low power](low_power.md).
- **Set up location services**: Configure the GNSS, Wi-Fi, and cellular positioning methods and their fallback priorities, as described in [Location method priorities](configuration.md#location-method-priorities). For more information about the positioning methods, see [nRF Cloud location services](https://docs.nrfcloud.com/docs/platform/location-services).
- **Set up testing and CI**: Run tests on real hardware or emulated targets, and integrate with CI pipelines, as described in [Testing and CI setup](test_and_ci_setup.md).
- **Troubleshoot issues**: Use the shell commands, the debugging tools, the Memfault integration, and modem tracing, as described in [Tooling and troubleshooting](tooling_troubleshooting.md).
