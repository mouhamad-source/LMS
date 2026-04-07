#include "platform/win/DeviceWin.h"

#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#include <comdef.h>
#include <Wbemidl.h>
#pragma comment(lib, "wbemuuid.lib")
#endif

#include <iostream>

namespace MouSoun {
    namespace LMS {

        std::string DeviceWin::retrieveSerialFromWMI() const {
            std::string serial = "UNKNOWN";
            HRESULT hres;

            // Initialize COM
            hres = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            if (FAILED(hres)) return serial;

            hres = CoInitializeSecurity(
                nullptr, -1, nullptr, nullptr,
                RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE,
                nullptr, EOAC_NONE, nullptr
            );
            if (FAILED(hres)) {
                CoUninitialize();
                return serial;
            }

            IWbemLocator* pLoc = nullptr;
            hres = CoCreateInstance(
                CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                IID_IWbemLocator, reinterpret_cast<LPVOID*>(&pLoc)
            );
            if (FAILED(hres)) {
                CoUninitialize();
                return serial;
            }

            IWbemServices* pSvc = nullptr;
            hres = pLoc->ConnectServer(
                _bstr_t(L"ROOT\\CIMV2"), nullptr, nullptr, nullptr,
                0, nullptr, nullptr, &pSvc
            );
            if (FAILED(hres)) {
                pLoc->Release();
                CoUninitialize();
                return serial;
            }

            hres = CoSetProxyBlanket(
                pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                nullptr, EOAC_NONE
            );
            if (FAILED(hres)) {
                pSvc->Release();
                pLoc->Release();
                CoUninitialize();
                return serial;
            }

            IEnumWbemClassObject* pEnumerator = nullptr;
            hres = pSvc->ExecQuery(
                bstr_t("WQL"),
                bstr_t("SELECT SerialNumber FROM Win32_PhysicalMedia"),
                WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
                nullptr, &pEnumerator
            );
            if (FAILED(hres)) {
                pSvc->Release();
                pLoc->Release();
                CoUninitialize();
                return serial;
            }

            IWbemClassObject* pclsObj = nullptr;
            ULONG uReturn = 0;

            while (pEnumerator && SUCCEEDED(pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn)) && uReturn) {
                VARIANT vtProp;
                HRESULT hr = pclsObj->Get(L"SerialNumber", 0, &vtProp, 0, nullptr);
                if (SUCCEEDED(hr) && vtProp.bstrVal != nullptr) {
                    serial = _bstr_t(vtProp.bstrVal);
                    VariantClear(&vtProp);
                }
                pclsObj->Release();
            }

            // Cleanup
            if (pEnumerator) pEnumerator->Release();
            if (pSvc) pSvc->Release();
            if (pLoc) pLoc->Release();
            CoUninitialize();

            return serial;
        }

        DeviceWin::DeviceWin()
        {
            fetchSerialNumber(); 
        }

        void DeviceWin::fetchSerialNumber() {
            serialNumber_ = retrieveSerialFromWMI();
            computeHash(); 
        }
    }
}
