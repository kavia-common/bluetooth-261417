#ifndef ZILKER_BLUEZAGENTHELPER_H
#define ZILKER_BLUEZAGENTHELPER_H

#include <gio/gio.h>
#include "gdbusBluez.h"

struct agentMethodCb
{
    int (*reqConfirmation)(const gchar *, guint ui32PassCode, void *);
    int (*reqAuth)(const gchar *, void *);
    int (*reqPasskey)(const gchar *, void *);
};

/**
 * Register a BlueZ agent by acquiring the bus name.
 * @note this is called when bleconfd app created and bus acquired.
 * @param adapterPath
 * @param agentPath
 * @param capability The capability parameter can have the values
 *                   "DisplayOnly", "DisplayYesNo", "KeyboardOnly",
 *                   "NoInputNoOutput" and "KeyboardDisplay" which
 *                   reflects the input and output capabilities of the agent.
 * @param            callback for agent methods
 * @param
 */
void bluezAgentHelperRegister(const char *adapterPath, const char *agentPath, const char *capability, struct agentMethodCb *, void *);

void bluezAgentHelperUnregister(const char *adapterPath, const char *agentPath);

#endif
