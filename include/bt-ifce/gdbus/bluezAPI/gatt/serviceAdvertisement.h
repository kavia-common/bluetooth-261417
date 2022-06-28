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

#ifndef ZILKER_BLUEZ_DBUS_BLE_ADV_H
#define ZILKER_BLUEZ_DBUS_BLE_ADV_H

#include <stdbool.h>
#include <gdbusBluez.h>

#define BLE_APPEARANCE_TABLET 0x0087

/**
 * Create basic advertisement data for a set of services
 * @param serviceUuids the 128 bit service uuids to advertise, terminated with NULL
 * @param localName the localName to set on the advertisement (optional, recommended.)
 *        Note: this shall be the same as the device LocalName (Bluetooth Core Supplement, 1.2).
 *        @see bluez_adapter1_get_name
 * @return A structured BLE advertisement, as a D-Bus interface, that can be added
 *         to an object skeleton via bluez_object_skeleton_set_leadvertisement1
 */

/**
 * Create basic advertisement data for a set of services
 * @param serviceUuids the 128 bit service uuids to advertise, terminated with NULL
 * @param localName the localName to set on the advertisement (optional, recommended.)
 *        Note: this shall be the same as the device LocalName (Bluetooth Core Supplement, 1.2).
 *        @see bluez_adapter1_get_name
 * @param discoverable This will override the adapter's Discoverable property. Set this to true to make the
 *                     advertisement scannable.
 * @param timeoutSecs Set this to a nonzero to set the advertisement's Limited Discoverable flag.
 *                    After the timeout, the advertisement will no longer be scannable.
 * @return An advertisement, or NULL on failure. Use g_object_ref/unref (or g_autoptr) when acquiring/discarding
 *         references.
 */
BluezLEAdvertisement1 *serviceAdvertisementCreate(const char *const *serviceUuids, const char *localName, bool discoverable, uint16_t timeoutSecs);

#endif //ZILKER_BLUEZ_DBUS_BLE_ADV_H
