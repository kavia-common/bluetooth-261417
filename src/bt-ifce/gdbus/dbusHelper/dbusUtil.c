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
#include "dbusCommon.h"

#define G_LOG_DOMAIN _LOG_DOMAIN "-util"

#include <glib.h>
#include <gio/gio.h>
#include <gdbusFreedesktop.h>

GDBusNodeInfo *dbusUtilIntrospect(const char *busName, const char *objectPath)
{
    GError *error = NULL;
    g_autoptr(DBusIntrospectable) introspector = dbus_introspectable_proxy_new_for_bus_sync(G_BUS_TYPE_SYSTEM,
                                                                                            G_DBUS_PROXY_FLAGS_NONE,
                                                                                            busName,        /* bus name */
                                                                                            objectPath,     /* object path */
                                                                                            NULL,           /* cancellable */
                                                                                            &error);
    g_autofree gchar *xml = NULL;

    gboolean ok = dbus_introspectable_call_introspect_sync(introspector,
                                                           &xml,
                                                           NULL,
                                                           &error);

    GDBusNodeInfo *nodeInfo = NULL;

    if (ok == TRUE)
    {
        g_clear_error(&error);

        nodeInfo = g_dbus_node_info_new_for_xml(xml, &error);
        if (nodeInfo == NULL)
        {
            g_critical("Unable to parse introspection XML: %s", error->message);
        }
    }

    g_clear_error(&error);

    return nodeInfo;
}

GSList *dbusUtilFindSubpaths(const char *busName, const char *objectPath)
{
    g_autoptr(GDBusNodeInfo) nodeInfo = dbusUtilIntrospect(busName, objectPath);
    GSList *paths = NULL;

    if (nodeInfo != NULL)
    {
        for (size_t i = 0;
             nodeInfo->nodes != NULL && nodeInfo->nodes[i] != NULL && nodeInfo->nodes[i]->path != NULL;
             i++)
        {
            paths = g_slist_append(paths, g_strdup(nodeInfo->nodes[i]->path));
        }
    }

    return paths;
}
