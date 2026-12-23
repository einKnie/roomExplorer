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
#include "repairItem.h"
#include "stackable.h"

RepairItem::RepairItem(Logger *log, Being *owner, Stackable::stackableType_e type, const char *name, int mod)
 : Stackable(log, name) {
  m_mod   = mod;
  m_owner = owner;
  m_type  = type;
  m_log->debug("created repair item");
}

RepairItem::~RepairItem() {
  m_log->debug("destroyed repair item");
}

void RepairItem::use() {
  m_log->debug("RepairItem: use");
  switch(m_type) {
    case Stackable::EArmorRepair:
      // repair should add a fixed(?) amount, or relative?
      // but i don't have access to armor from being?...
      // possible solution: m_owner->addDefense(d, bool inc_max) -> allow increase of max defense only for improve -> logic stays in player
      m_owner->addDefense(m_mod);
      break;
    default:
      m_log->warning("RepairItem: not a repairItem type: %d", m_type);
  }
  sub();
}

char* RepairItem::represent() {
  memset(m_repr, '\0', sizeof(m_repr));

  if (m_cnt > 1) {
    sprintf(m_repr, "%d %ss", m_cnt, m_name);
  } else {
    sprintf(m_repr, "A %s", m_name);
  }
  return m_repr;
}
