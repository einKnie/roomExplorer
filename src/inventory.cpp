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
#include "inventory.h"
#include <sys/ioctl.h>


Inventory::Inventory(Logger *log, Being *owner) {
  m_log = log;
  m_log->debug("creating inventory...");
  m_items = new LiList<Weapon>();
  m_armor = NULL;
  m_stackables = new LiList<Stackable>();
  initStackables(owner);

  m_gold = 0;
  m_mood_effect = 0;
}

Inventory::~Inventory() {
  m_log->debug("destroying inventory...");
  delete m_items;
  m_stackables->free();
  delete m_stackables;
  delete m_armor;
}

void Inventory::initStackables(Being *owner) {
  m_stackables->add(new HealthItem(m_log, owner, Stackable::EHealthSmall, "Snack", 5));
  m_stackables->add(new HealthItem(m_log, owner, Stackable::EHealthLarge, "Meal", 15));
  m_stackables->add(new RepairItem(m_log, owner, Stackable::EArmorRepair, "Sewing Kit", 10));
  m_stackables->add(new ImproveItem(m_log, owner, Stackable::EArmorImprove, "Cloth", 10));
}

int Inventory::addItem(Weapon *item) {
  if (!item) return 0;
  if ( m_items->add(item)) {
    m_mood_effect += item->Mood();
    return 1;
  }
  return 0;
}

int Inventory::addArmor(Armor *armor) {
  if (!armor) return 0;
  m_armor = armor;
  m_mood_effect += armor->Mood();

  return 0;
}

Armor *Inventory::getArmor() {
  return m_armor;
}

int Inventory::removeItem(Weapon *item) {
  if (!item) return 0;
  if (m_items->remove(item)) {
    m_mood_effect -= item->Mood();
    return 1;
  }
  return 0;
}

/// @deprecated
int Inventory::useItem(Weapon *item) {
  if (!item) {
    // use a random item
  } else {
    // use the specified item
  }
  return 1;
}

LiList<Weapon>* Inventory::getItems() {
  return m_items;
}

Weapon* Inventory::getRandomItem() {
  return m_items->get_random();
}

bool Inventory::checkItem(Weapon *item) {
  if (m_items->find(item) == NULL) return false;
  return true;
}

Stackable* Inventory::findStackable(Stackable::stackableType_e type) {
  Stackable *res = NULL;
  m_log->debug("looking for stackable");
  for (res = m_stackables->Head(); res != NULL; res = m_stackables->Next()) {
    if (res->getType() == type) {
      break;
    }
  }

  return res;
}

LiList<Stackable>* Inventory::getStackables() {
  return m_stackables;
}

int Inventory::addStackable(Stackable::stackableType_e type) {

  Stackable *res = findStackable(type);
  if (res) {
    return res->add();
  }
  return 0;
}

int Inventory::removeStackable(Stackable::stackableType_e type) {

  Stackable *res = findStackable(type);
  if (res) {
    return res->sub();
  }
  return 0;
}

int Inventory::setStackable(Stackable::stackableType_e type, int cnt) {

  Stackable *res = findStackable(type);
  if (res) {
    return res->set(cnt);
  }
  return 0;
}

int Inventory::getStackable(Stackable::stackableType_e type) {

  Stackable *res = findStackable(type);
  if (res) {
    return res->getCnt();
  }
  return 0;
}

int Inventory::useStackable(Stackable::stackableType_e type) {

  Stackable *res = findStackable(type);
  if (res && (res->getCnt() > 0)) {
    m_log->debug("Found stackable of type %d", type);
    res->use();
    return 1;
  }
  m_log->debug("Did not find stackable of type %d", type);
  return 0;
}

void Inventory::addGold(int gold) {
  m_gold += gold;
}

bool Inventory::subGold(int gold) {
  if ((m_gold - gold) >= 0) {
    m_gold -= gold;
    return true;
  }
  return false;
}

void Inventory::setGold(int gold) {
  m_gold = gold;
}

int Inventory::getGold() {
  return m_gold;
}

int Inventory::getTotalMoodChange() {
  return m_mood_effect;
}
