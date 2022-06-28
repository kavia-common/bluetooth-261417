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

#include <gdbusBluez.h>

#ifndef ZILKER_BLUEZ_DBUS_ADAPTERUTILS_H
#define ZILKER_BLUEZ_DBUS_ADAPTERUTILS_H

/**
 * Get a proxy for the default Adapter1 interface. A Non-NULL response guarantees
 * the BlueZ stack and D-Bus are operational, and that BlueZ accepts this application's messages.
 * @return [nullable] an adapter proxy to be used with bluez_adapter1... APIs.
 * When finished, use g_object_unref() or declare as a g_autoptr(BluezAdapter1)
 */
BluezAdapter1 *bluezAdapterUtilsGetDefault(void);

/**
 * Get the controller index for an adapter
 * @param adapter
 * @return A non-negative integer on success, or -1 on failure
 */
int8_t bluezAdapterUtilsGetIndex(BluezAdapter1 *adapter);

/**
 * Get the object path for an adapter
 * @param adapter
 * @return The object path. This is only valid while the adapter object is alive.
 */
inline const char *bluezAdapterUtilsGetObjectPath(BluezAdapter1 *adapter)
{
    if (adapter == NULL)
    {
        return NULL;
    }

    return g_dbus_proxy_get_object_path(G_DBUS_PROXY(adapter));
}

#endif //ZILKER_BLUEZ_DBUS_ADAPTERUTILS_H
