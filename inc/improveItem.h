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
#ifndef _IMPROVE_ITEM_H_
#define _IMPROVE_ITEM_H_

#include "stackable.h"

class ImproveItem : public Stackable {
private:

public:
  ImproveItem(Logger *log, Being *owner, Stackable::stackableType_e type, const char *name, int hmod);
  ~ImproveItem();

  void use();
  char* represent();
};

#endif //_IMPROVE_ITEM_H_
