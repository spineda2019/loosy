# Loosy

Stops you from going loosy-goosy with your lights

## Project Structure

Main project structure should be along the lines of:

* libpicopp
    * Reusable library for C++-ified Pi Pico APIs, hopefully more type safe than
      the raw C APIs, with automatic lifetime management.
* server
    * Server application running on the PiPico. Should pick up sensor data and
      serve it to its dedicated client.
* client
    * Host-agnostic (with _some_ type of operating system) client app that
      connects with the server on the PicoW.

## Wire Contract

Prefixed TCP. First 2 bytes is a BE u16 describing the length of the rest of
the payload. A single Framed message should have the following contents:

### Pico Server to Client

A Header:

| Byte(s)   | Type | Description                                            |
|-----------|------|--------------------------------------------------------|
| 1-2       | u16  | Length of rest of payload                              |
| 3         | u8   | Status Enumeration (See A)                             |

When byte 3 indicates a Heartbeat, there shall be no additional bytes in the
payload

When byte 3 indicates an Event, the remaining bytes will have this structure:

| Byte(s) | Type | Description               |
|---------|------|---------------------------|
| 4       | u8   | Event Enumeration (See B) |

When byte 3 indicates an Error, the remaining bytes will have this structure:

| Byte(s) | Type | Description                        |
|---------|------|------------------------------------|
| 4       | u8   | Error Enumeration (See C)          |
| 5..N    | str  | Optional string in remaining space |

### More field detail

* A: Byte 3 of the payload is one of the following enumerations
    * 0: Heartbeat; notifies client that server is still up.
    * 1: Event; indicates there is an event the server needs to inform the
      client of, such as Sensor threshold
    * 2: Error; indicates some type of hardware error on the server
    * Other: unused
* B: An event enumeration can take one of the following values
    * 0: LightThresholdExceeded; light levels have been high for a long time
    * 1: LightClear; light levels fell back down beloe threshold
* C: An error enumeration can take one of the following values
    * 0: Sensore fault

### Flow

When the client connects to the PICO server, the server should immediately send
a heartbeat payload.

The client must respond to all messages with the 2 bytes "OK"
