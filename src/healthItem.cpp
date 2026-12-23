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
#include "healthItem.h"

HealthItem::HealthItem(Logger *log, Being *owner, Stackable::stackableType_e type, const char *name, int mod)
 : Stackable(log, name) {
  m_mod   = mod;
  m_owner = owner;
  m_type  = type;
  m_log->debug("created health item");
}

HealthItem::~HealthItem() {
  m_log->debug("destroyed health item");
}

void HealthItem::use() {
  m_log->debug("HealthItem: use");

  m_owner->addHealth(m_mod);
  sub();
}

char* HealthItem::represent() {
  memset(m_repr, '\0', sizeof(m_repr));

  m_log->debug("HealthItem Represent: %d %s +%d", m_cnt, m_name, m_mod);

  if (m_cnt > 1) {
    sprintf(m_repr, "%d %ss", m_cnt, m_name);
  } else {
    sprintf(m_repr, "A %s", m_name);
  }
  return m_repr;
}
