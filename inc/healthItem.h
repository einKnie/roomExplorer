/******************************************************************************
 *   _____
 *  |  __ \
 *  | |__) |___   ___  _ __ ___
 *  |  _  // _ \ / _ \| '_ ` _ \
 *  | | \ \ (_) | (_) | | | | | |
 *  |_|__\_\___/ \___/|_| |_| |_|
 *  |  ____|          | |
 *  | |__  __  ___ __ | | ___  _ __ ___ _ __
 *  |  __| \ \/ / '_ \| |/ _ \| '__/ _ \ '__|
 *  | |____ >  <| |_) | | (_) | | |  __/ |
 *  |______/_/\_\ .__/|_|\___/|_|  \___|_|
 *              | | <einKnie@gmx.at>
 *              |_| v0.2
 *****************************************************************************/
#ifndef _HEALTH_ITEM_H_
#define _HEALTH_ITEM_H_

#include "stackable.h"

class HealthItem : public Stackable {
private:

public:
  HealthItem(Logger *log, Being *owner, Stackable::stackableType_e type, const char *name, int mod);
  ~HealthItem();

  void use();
  char* represent();
};

#endif //_HEALTH_ITEM_H_
