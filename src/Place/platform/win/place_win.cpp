
#include "platform/win/place_win.h"
#include <stdexcept>
#include <vector>
#pragma comment(lib, "Advapi32.lib")
#pragma comment(lib, "Crypt32.lib")
#include <windows.h>
#include <wincrypt.h>

// In this implementation, "regPath" is interpreted as a registry key path (under HKEY_CURRENT_USER)
// and we use the value name "LicenseData" for storing the binary blob.
namespace i3 {
    namespace LMS {
        std::string place_win::Read_secure(const std::string& regPath) {
            HKEY hKey;
            // Open the registry key.
            if (RegOpenKeyExA(HKEY_CURRENT_USER, regPath.c_str(), 0, KEY_READ, &hKey) != ERROR_SUCCESS)
                throw std::runtime_error("Unable to open registry key");

            DWORD dataSize = 0;
            if (RegQueryValueExA(hKey, "LicenseData", nullptr, nullptr, nullptr, &dataSize) != ERROR_SUCCESS) {
                RegCloseKey(hKey);
                throw std::runtime_error("Unable to query registry value size");
            }
            std::vector<BYTE> buffer(dataSize);
            if (RegQueryValueExA(hKey, "LicenseData", nullptr, nullptr, buffer.data(), &dataSize) != ERROR_SUCCESS) {
                RegCloseKey(hKey);
                throw std::runtime_error("Unable to read registry value");
            }
            RegCloseKey(hKey);

            DATA_BLOB inputBlob;
            inputBlob.pbData = buffer.data();
            inputBlob.cbData = dataSize;
            DATA_BLOB outputBlob;
            if (!CryptUnprotectData(&inputBlob, nullptr, nullptr, nullptr, nullptr, 0, &outputBlob))
                throw std::runtime_error("DPAPI decryption failed");

            std::string result(reinterpret_cast<char*>(outputBlob.pbData), outputBlob.cbData);
            LocalFree(outputBlob.pbData);
            return result;
        }

        void place_win::write_secure(const std::string& regPath, const std::string& data) {
            DATA_BLOB inputBlob;
            inputBlob.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(data.data()));
            inputBlob.cbData = static_cast<DWORD>(data.size());
            DATA_BLOB outputBlob;
            if (!CryptProtectData(&inputBlob, L"License", nullptr, nullptr, nullptr, 0, &outputBlob))
                throw std::runtime_error("DPAPI encryption failed");

            HKEY hKey;
            if (RegCreateKeyExA(HKEY_CURRENT_USER, regPath.c_str(), 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) {
                LocalFree(outputBlob.pbData);
                throw std::runtime_error("Unable to create/open registry key");
            }
            if (RegSetValueExA(hKey, "LicenseData", 0, REG_BINARY, outputBlob.pbData, outputBlob.cbData) != ERROR_SUCCESS) {
                RegCloseKey(hKey);
                LocalFree(outputBlob.pbData);
                throw std::runtime_error("Unable to set registry value");
            }
            RegCloseKey(hKey);
            LocalFree(outputBlob.pbData);
        }

        bool place_win::exists_secure(const std::string& regPath) {
            HKEY hKey;
            // Try opening the key.
            if (RegOpenKeyExA(HKEY_CURRENT_USER, regPath.c_str(), 0, KEY_READ, &hKey) != ERROR_SUCCESS)
                return false;

            DWORD dataSize = 0;
            LONG result = RegQueryValueExA(hKey, "LicenseData", nullptr, nullptr, nullptr, &dataSize);
            RegCloseKey(hKey);
            return (result == ERROR_SUCCESS && dataSize > 0);
        }
    }
}
