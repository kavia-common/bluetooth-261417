#include "gatt.h"

typedef struct BleGattService
{
  gatt_service_desc_t service_def;
  gatt_characteristic_desc_t listof_chars[10];
  unsigned short ui16NumberOfGattChar;
} bleGattService;

typedef struct BleGattInfo{
  bleGattService gattService[10];
  int nNumGattServices;
} bleGattInfo;

void bleGattServiceInit(bleGattInfo *gattInfo);
int exportServices(GDBusObjectManagerServer *object_manager, const gchar *object_path_root);
