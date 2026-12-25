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

#include <Windows.h>
#include <tchar.h>
#include <wtsapi32.h>
#include <Shlwapi.h>
#include <Userenv.h>
#include <shellapi.h>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cwchar>
#include <cstdarg>
