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
#include "player.h"
#include "being.h"
#include "stackable.h"

const mental_state_t CMentalStates[] = {
  {EMindBroken,               -500, -100, "broken"},
  {EMindFailing,              -99,   -70, "your mind failing"},
  {EMindTwitchy,              -79,   -50, "twitchy"},
  {EMindNervous,              -49,   -40, "nervous"},
  {EMindPerturbed,            -39,   -30, "perturbed"},
  {EMindWorried,              -29,   -10, "worried"},
  {EMindFine,                  -9,    10, "fine"},
  {EMindHappy,                 11,    30, "happy"},
  {EMindEcstatic,              31,    50, "ecstatic"},
  {EMindDangerouslyEcstatic,   51,   500, "dangerously ecstatic"}
};

Player::Player(Logger *log) : Being(log) {

  m_health = CMaxHealth;
  m_dmg    = CDefaultPlayerDmg;
  m_def    = CDefaultPlayerDef;
  m_acc    = CDefaultPlayerAcc;

  m_shy    = false;
  m_type   = ETypePlayer;

  m_inv = new Inventory(m_log, this);
  m_activeItem = NULL;

  /// TESTING
  m_inv->setStackable(Stackable::EHealthSmall, 5);
  m_inv->setStackable(Stackable::EHealthLarge, 2);
  m_inv->setStackable(Stackable::EArmorRepair, 1);
  m_inv->setStackable(Stackable::EArmorImprove, 1);
  /// TESTING

  m_log->debug("Player constructed");
}

Player::~Player() {
  delete m_inv;
  m_log->debug("Player destructed");
}

const char* Player::getMentalHealthStr() {
  int mind = CDefaultMentalHealth + m_inv->getTotalMoodChange();

  for (unsigned int i = 0; i < (sizeof(CMentalStates) / sizeof(mental_state_t)); i++) {
    if ((mind > CMentalStates[i].max)) {
      // move on
      continue;
    } else {
      return CMentalStates[i].str;
    }
  }
  m_log->error("should never get here, mental state invalid");
  return "";
}

mental_state_e Player::getMentalState() {
  int mind = CDefaultMentalHealth + m_inv->getTotalMoodChange();

  for (unsigned int i = 0; i < (sizeof(CMentalStates) / sizeof(mental_state_t)); i++) {
    if ((mind > CMentalStates[i].max)) {
      // move on
      continue;
    } else {
      return CMentalStates[i].state;
    }
  }
  m_log->error("should never get here, mental state invalid");
  return EMindFine;
}

int Player::takeDamage(int dmg) {
  m_log->debug("Player: taking %d raw damage", dmg);
  int d = dmg;
  if (m_inv->getArmor() != NULL) {
    int def = m_inv->getArmor()->use();
    d -= def;
    m_log->debug("Player: armor reduced dmg taken from %d to %d", dmg, d);
  }
  return Being::takeDamage(d);
}

Armor *Player::getArmor() {
  return m_inv->getArmor();
}

bool Player::didArmorBreakNow() {
  static bool last = false;
  bool ret = false;

  if (m_inv->getArmor() != NULL) {
    bool current = (m_inv->getArmor()->Health() > 0);

    if (last && !current) {
      m_log->debug("Player: armor broke this round");
      ret = true;
    }

    last = current;
  }
  return ret;
}

void Player::restoreHealth(int heal) {
  if (heal < 0 || ((m_health + heal) > CMaxHealth))
    m_health = CMaxHealth;
  else
    m_health += heal;
}

int Player::getGold() {
  return m_inv->getGold();
}

void Player::addGold(int gold) {
  m_inv->addGold(gold);
}

bool Player::subGold(int gold) {
  return m_inv->subGold(gold);
}

void Player::setGold(int gold) {
  m_inv->setGold(gold);
}

Weapon* Player::setActiveItem(Weapon *item) {
  if (!item) {
    m_activeItem = getRandomItem();
  } else {
    m_activeItem = item;
  }
  return m_activeItem;
}

Weapon* Player::getActiveItem() {
  return m_activeItem;
}

void Player::addItem(Weapon *item) {
  m_inv->addItem(item);
}

void Player::addArmor(Armor *armor) {
  m_inv->addArmor(armor);
}


int Player::loseItem(Weapon *item) {
  return m_inv->removeItem(item);
}

Weapon* Player::getRandomItem() {
  return m_inv->getRandomItem();
}

LiList<Weapon>* Player::getItems() {
  return m_inv->getItems();
}

LiList<Stackable>* Player::getStackables() {
  return m_inv->getStackables();
}

int Player::useItem(Weapon *item) {
  Weapon *it = item;
  if (!it || !m_inv->checkItem(it)) it = m_activeItem;
  if (!it) return 0;

  int ret = it->use();
  int dmgmod = 0;

  // TODO: account for accuracy

  // factor in mental state
  switch(getMentalState()) {
    case EMindBroken:     dmgmod = -2; break;   // less penalty bc you fight harder with a borken mind
    case EMindFailing:    dmgmod = -10; break;
    case EMindTwitchy:    dmgmod = -8; break;
    case EMindNervous:    dmgmod = -6; break;
    case EMindPerturbed:  dmgmod = -4; break;
    case EMindWorried:    dmgmod = -2; break;
    case EMindFine:       dmgmod =  0; break;
    case EMindHappy:      dmgmod = 10; break;
    case EMindEcstatic:   dmgmod = 15; break;
    case EMindDangerouslyEcstatic: dmgmod = -5; break;  // penalty because you're not thinking straight
    default: break;
  }
  ret += dmgmod;
  if (ret < 0) ret = 0;

  return ret;
}

int Player::useStackableItem(Stackable::stackableType_e type) {
  m_log->debug("Player: using stackable item (%d)", type);
  return m_inv->useStackable(type);
}
