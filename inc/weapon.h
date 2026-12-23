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
#ifndef _WEAPON_H_
#define _WEAPON_H_

#include "item.h"

class Weapon : public Item {
private:
  static const int CHitChanceCrit = 80;
  static const int CHitChanceFail = 20;

  static const int CFailedHitPenalty = 10;
  static const int CCriticalHitBonus = 10;

  static const int CGoldPerDamage = 10;

  int m_damage;

  void calcValue();

public:

  Weapon(Logger *log);

  /// @brief Individual Constructor
  /// @deprecated
  /// Creates an item with predefined name, damage and health
  Weapon(Logger *log, const char *name, unsigned int damage = 0, unsigned int health = HEALTH_MAX);

  ~Weapon();

  /// @brief return item damage
  unsigned int Damage();
  int use();
  void logStats();

};


#endif // _WEAPON_H_
