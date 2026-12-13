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
