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

#include "item.h"
#include <string.h>

unsigned int Item::nItems = 0;

bool operator==(const Item& lhs, const Item& rhs) {
  return (lhs.no == rhs.no);
}

const char Item::CItemStateStr[][MAX_STATE_LEN] = {
  "broken",
  "almost broken",
  "damaged",
  "fine",
  "new"
};

Item::Item(Logger *log) {
  no = nItems;
  nItems++;
}

Item::~Item() {}

item_state_e Item::getState() {
  if (m_health <= EBroken)  return EBroken;
  if (m_health <= ERavaged) return ERavaged;
  if (m_health <= EDamaged) return EDamaged;
  if (m_health <= EHealthy) return EHealthy;
  return EMax;
}

unsigned int Item::Health() {
  return m_health;
}

int Item::Mood() {
  return m_mood_effect;
}

int Item::Value() {
  return m_value;
}

const char* Item::represent() {
  return repr_str;
}
