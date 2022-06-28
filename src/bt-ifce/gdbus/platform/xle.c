#include "gatt.h"

//=============================================================================
// platform specific callbacks here
gboolean
device_information_get_system_id(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformationSystemId \n");

  gchar *systemID = "3C9872F8DA9F";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(systemID));

  return TRUE;
}

gboolean
device_information_get_model_number(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformationmodelNumber \n");

  gchar *modelNumber = "WNXL11BWL";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(modelNumber));
  return TRUE;
}

gboolean
device_information_get_serial_number(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformationSerialNumber\n");

  gchar *SerialNumber= "WN18A0C0044";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(SerialNumber));

  return TRUE;
}
gboolean
device_information_get_firmware_version(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformatioFirmwareVersion\n");

  gchar *firmwareVersion= "4.0.0-mod";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(firmwareVersion));

  return TRUE;
}

gboolean
device_information_get_hardware_version(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformatioHardwareVersion\n");

  gchar *hardwareVersion= "WNXL11BWL";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(hardwareVersion));

  return TRUE;
}

gboolean
device_information_get_software_version(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformatioSoftwareVersion\n");

  gchar *softwareVersion= "220613.0.0.0";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(softwareVersion));

  return TRUE;
}

gboolean
device_information_get_manufacturer_name(BluezGattCharacteristic1 *object, GDBusMethodInvocation *invocation,
  GVariant * __unused(options))
{
  g_info("getting deviceInformationManufacturerName\n");

  gchar *manufacturerName= "WNC";
  bluez_gatt_characteristic1_complete_read_value(
    object,
    invocation,
    g_variant_new_bytestring(manufacturerName));

  return TRUE;
}

static GVariant* get_manufacturer_data()
{
  int i, n;
  gchar *serial_number = "WN18A0C0044";

  GVariantBuilder builder;
  g_variant_builder_init(&builder, G_VARIANT_TYPE("ay"));

  // add in product id
  g_variant_builder_add(&builder, "y", 0x03);
  g_variant_builder_add(&builder, "y", 0x01);

  for (i = 0, n = strlen(serial_number); i < n; ++i)
    g_variant_builder_add(&builder, "y", (guint8) serial_number[i]);

  return g_variant_builder_end(&builder);
}

void
app_advertisement_setup(BluezLEAdvertisement1 *advertisement)
{
  bluez_leadvertisement1_set_discoverable(advertisement, TRUE);

  // last 2 bytes of mac address
  bluez_leadvertisement1_set_local_name(advertisement, "XLESETUP-8713");

  GVariantBuilder builder;
  g_variant_builder_init(&builder, G_VARIANT_TYPE("a{qv}"));
  g_variant_builder_add(&builder, "{qv}", 0x07a3, get_manufacturer_data());

  bluez_leadvertisement1_set_manufacturer_data(advertisement,
    g_variant_builder_end(&builder));

}
