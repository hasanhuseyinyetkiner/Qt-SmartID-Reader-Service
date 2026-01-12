# Qt-CardBarcode-Service

A robust C++/Qt-based service designed to handle Smart Card (PCSC) and Barcode (Serial) reading operations. This service acts as a daemon, exposing card/barcode data via **D-Bus** for seamless integration with other local applications and validating Identifiers via **REST API**.

## 🚀 Features

- **Smart Card Integration:** Supports PCSC-compliant readers with ISO 14443A UID reading.
- **AES Decryption:** Built-in support for decrypting secure card data using OpenSSL (AES-128-CBC).
- **Barcode Scanner Support:** Handles serial port communication for QR and Barcode readers.
- **D-Bus Interface:** Publishes identifiers to the session bus (`com.MepsanService.IdReaderInterface`) for inter-process communication.
- **Cloud Validation:** Automatically checks card IDs against a remote web service.
- **Configurable:** Uses `QSettings` for easy toggling of encryption and device statuses.

## 🛠️ Prerequisites

To build and run this project, you need:

- **Qt 5 / 6** (Core, Network, DBus modules)
- **PCSC-lite** development headers:
  ```bash
  sudo apt install libpcsclite-dev
  ```
- **OpenSSL** development headers:
  ```bash
  sudo apt install libssl-dev
  ```
- A PCSC-compatible smart card reader.
- A serial barcode/QR scanner.

## 📦 Building

1. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/Qt-CardBarcode-Service.git
   cd Qt-CardBarcode-Service
   ```
2. Run qmake and make:
   ```bash
   qmake CardReader.pro
   make
   ```

## 🖥️ Usage

The application runs as a console service. Once started, it:
1. Polls for smart cards every 500ms.
2. Listens for barcode data on the configured serial port.
3. Emits signals over D-Bus when a new ID is detected.

### D-Bus Interface
- **Service:** `com.MepsanService.IdReceiverService`
- **Path:** `/IdReceiverServicePath`
- **Interface:** `com.MepsanService.IdReaderInterface`

## ⚠️ Security Note

**Important:** This repository contains placeholders for AES keys and API endpoints. 
- Ensure you replace the hardcoded keys in `cardreader.cpp` with your own secure key management system.
- Update the `checkCardId` URL to point to your backend validation service.

## 📄 License

This project is licensed under the [MIT License](LICENSE) (or your preferred license).
