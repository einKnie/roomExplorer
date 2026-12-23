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
#ifndef _REPAIR_ITEM_H_
#define _REPAIR_ITEM_H_

#include "stackable.h"

class RepairItem : public Stackable {
private:

  const int CImproveArmorAmount = 10;

public:
  RepairItem(Logger *log, Being *owner, Stackable::stackableType_e type, const char *name, int hmod);
  ~RepairItem();

  void use();
  char* represent();
};

#endif //_REPAIR_ITEM_H_
