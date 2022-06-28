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

#include "bluezAPICommon.h"
#define G_LOG_DOMAIN _LOG_DOMAIN "-serviceAdvertisement"

#include <glib.h>
#include <stdint.h>
#include "gatt/serviceAdvertisement.h"

#define BLE_ADV_TXPOWER_NO_PREFERENCE 0x7f

BluezLEAdvertisement1 *serviceAdvertisementCreate(const char *const *serviceUuids, const char *localName, bool discoverable, uint16_t timeoutSecs)
{
    g_autofree char *uuidList = g_strjoinv(",", (gchar **) serviceUuids);
    g_debug("Creating advertisement with service uuids [%s]", uuidList);

    BluezLEAdvertisement1 *advInterface = bluez_leadvertisement1_skeleton_new();

    bluez_leadvertisement1_set_appearance(advInterface, BLE_APPEARANCE_TABLET);
    bluez_leadvertisement1_set_type_(advInterface, "peripheral");

    if (discoverable)
    {
        bluez_leadvertisement1_set_discoverable(advInterface, TRUE);
    }

    if (timeoutSecs)
    {
        bluez_leadvertisement1_set_discoverable_timeout(advInterface, timeoutSecs);
        bluez_leadvertisement1_set_timeout(advInterface, timeoutSecs);
    }

    bluez_leadvertisement1_set_tx_power(advInterface, BLE_ADV_TXPOWER_NO_PREFERENCE);

    if (localName != NULL)
    {
        bluez_leadvertisement1_set_local_name(advInterface, localName);
    }

    bluez_leadvertisement1_set_service_uuids(advInterface, serviceUuids);

    return advInterface;
}
