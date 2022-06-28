//------------------------------ tabstop = 4 ----------------------------------
//
// Copyright (C) 2021 Comcast Corporation
//
// All rights reserved.
//
// This software is protected by copyright laws of the United States
// and of foreign countries. This material may also be protected by
// patent laws of the United States and of foreign countries.
//
// This software is furnished under a license agreement and/or a
// nondisclosure agreement and may only be used or copied in accordance
// with the terms of those agreements.
//
// The mere transfer of this software does not imply any licenses of trade
// secrets, proprietary technology, copyrights, patents, trademarks, or
// any other form of intellectual property whatsoever.
//
// Comcast Corporation retains all ownership rights.
//
//------------------------------ tabstop = 4 ----------------------------------

#ifndef XH_DBUSUTIL_H
#define XH_DBUSUTIL_H

#include <gio/gio.h>

/**
 * Find immediate subpaths (non-recursive) below a given root path.
 * @param objectPath Any valid D-Bus object path, including root ('/')
 * @return a list of strings, use g_slist_free_full(list, free) to release
 */
GSList *dbusUtilFindSubpaths(const char *busName, const char *objectPath);

/**
 * Introspect an object.
 * @param objectPath
 * @return a linked list
 */
GDBusNodeInfo *dbusUtilIntrospect(const char *busName, const char *objectPath);


#endif //XH_DBUSUTIL_H
