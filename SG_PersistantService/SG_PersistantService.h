/*
SG_PersistantService
by Michael Haephrati haephrati@gmail.com
Secured Globe Persistant Windows Service
©2019-2022 Secured Globe, Inc.
https://www.securedglobe.net

Explained in https://www.codeproject.com/Articles/5345258/Thank-You-for-Your-Service-Creating-a-Persistent-I

version 2.0	Nov 2022
*/

#pragma once

// Customizable values
#define SERVICE_NAME				_T("SG_PersistantService")// Service name

extern SERVICE_STATUS serviceStatus;
extern SERVICE_STATUS_HANDLE hServiceStatus;
extern HANDLE ghSvcStopEvent;

void WriteToLog(LPCTSTR lpText, ...);
std::wstring GetExePath();
BOOL CreateRegistryKey(HKEY hKeyParent, PWCHAR subkey);
BOOL writeStringInRegistry(HKEY hKeyParent, PWCHAR subkey, PWCHAR valueName, PWCHAR strData);
LONG GetStringRegKey(HKEY hKey, const std::wstring& strValueName, std::wstring& strValue, const std::wstring& strDefaultValue);
BOOL readStringFromRegistry(HKEY hKeyParent, PWCHAR subkey, PWCHAR valueName, std::wstring& readData);
DWORD GetServiceProcessID(SC_HANDLE hService);

std::wstring BuildQuotedServicePath(LPCWSTR szPath);
std::wstring BuildHostCommandLine(LPCWSTR hostExePath, LPCWSTR commandLineArguments);

void ReportServiceStatus(DWORD, DWORD, DWORD);
void WINAPI ServiceMain(DWORD dwArgCount, LPTSTR lpszArgValues[]);
DWORD WINAPI CtrlHandlerEx(DWORD dwControl, DWORD dwEventType, LPVOID pEventData, LPVOID pUserData);

