# DHCPSnooper 1.0

> **Status: Obsolete / Historical Archive (Created October 2006)**  
> This project was originally written in **October 2006** as a university project (Uni Kaiserslautern). It is no longer maintained and is published purely for historical, educational, and reference purposes.

**DHCPSnooper** is a C++ DHCP relay daemon with **RFC 3046 (DHCP Option 82)** injection and SNMP switch-topology discovery.

It enables **port-based IP address assignment** (mapping IP addresses to physical switch ports / wall sockets) even on networks where switches do not natively support DHCP Option 82.

---

## How It Works

1. DHCPSnooper intercepts incoming client DHCP requests on the configured interface, acting as a DHCP relay.
2. Using **SNMP** (`snmpget` / `snmpwalk` from Net-SNMP) and a configured switch topology (`topology.conf`), it traverses the network tree to locate the exact **edge switch and port** where the client's MAC address entered the network.
3. It injects a **DHCP Option 82** (`agent.circuit-id` / `agent.remote-id`) block into the packet and forwards it to an **ISC DHCPd** server.
4. On startup, DHCPSnooper automatically generates an ISC DHCPd include file (`include4dhcpd.conf` by default) from `ipscheme.conf` so ISC DHCPd can match Option 82 fields and assign the configured IP address for that physical port.

---

## Requirements

- **OS**: Linux (POSIX sockets, `g++`, `make`)
- **Compile-time**: `g++` (no external build-time libraries required)
- **Runtime**:
  - **Net-SNMP** CLI tools (`snmpget`, `snmpwalk`), e.g. on Debian/Ubuntu:
    ```bash
    sudo apt-get install snmp
    ```
  - **ISC DHCPd** (running on a separate host so it does not intercept client broadcasts before DHCPSnooper)

---

## Building

```bash
make
```

To clean object and backup files:

```bash
make clean
```

---

## Configuration

Inspect and adapt the configuration files in the repository root before running:

| File | Purpose |
| --- | --- |
| `base.conf` | Core daemon settings: ISC DHCP server IP (`dhcpserverip`), relay IP (`dhcprelayip`), listening interface (`listeninterface`), paths to `snmpget` / `snmpwalk`, and output path for the generated DHCPd include file (`dhcpconfigpath`). *(Declaration order in `base.conf` must be preserved.)* |
| `topology.conf` | Hierarchical switch topology (management IP, alias, MAC address or `auto` ARP resolution, SNMP auth flags such as `-v1 -c public`, and port-to-switch / `uplink` links). |
| `ipscheme.conf` | Maps `<switch_alias>, <port_label>, <ip_address>` entries (multiple IPs per port are supported). |
| `dhcpd.conf` | Minimal ISC DHCPd configuration that includes the generated `include4dhcpd.conf` file and logs Option 82 details. Copy both `dhcpd.conf` and the generated `include4dhcpd.conf` to your DHCP server. |

---

## Usage

```bash
./dhcpsnooper [options]
```

### CLI Options

| Flag | Description |
| --- | --- |
| `-q <SWITCH_IP>` | Query a switch via SNMP and print its description and interface/port labels (useful for discovering exact port names for `ipscheme.conf`). |
| `-t` | Parse configs and display the configured switch topology. |
| `-p` | Parse configs and display the complete internal tree structure. |
| `-d` | Enable verbose debug output (also enables profiling). |
| `-l` | Enable SNMP query-time profiling. |
| `-h` | Display usage help. |

---

## Documentation

- A detailed German manual is included in [`manual_ger/index.htm`](manual_ger/index.htm).
- Original project notes are preserved in [`README`](README).

---

## Historical Note

This codebase is an open-source archive of a 2006 C++ project. It is provided as-is for educational, archival, and reference purposes; modern compilers or network environments may require minor adjustments.

---

## Contact

Questions, feedback, or collaboration: **patric@tauworks.org**
