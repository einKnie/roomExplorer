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
#ifndef _INVENTORY_H_
#define _INVENTORY_H_

#include "roomExplorer.h"
#include "weapon.h"
#include "armor.h"
#include "healthItem.h"
#include "repairItem.h"
#include "improveItem.h"
#include "lilist.h"

/// @brief Inventory class
class Inventory {
private:

  Logger            *m_log;         ///< logger
  LiList<Weapon>    *m_items;       ///< item list
  LiList<Stackable> *m_stackables;  ///< stackable inventory items
  Armor             *m_armor;
  int                m_gold;        ///< total gold
  int                m_mood_effect; ///< total mood effect of all items in inventory

  Stackable* findStackable(Stackable::stackableType_e type);

public:
  Inventory(Logger *log, Being *owner);
  ~Inventory();

  /// @brief Initialize stackables list
  /// This adds all basic stackables
  /// @param [in] owner the Being object that owns this inventory
  /// @todo Maybe think of a better way to do this
  void initStackables(Being *owner);

  /// @brief Add an item to the inventory
  /// @param[in] item an item
  /// @return 1 on success, 0 on failure
  int addItem(Weapon *item);

  /// @brief Add armor to the inventory
  /// @param[in] armor a piece of armor
  /// @return 1 on success, 0 on failure
  int addArmor(Armor *armor);

  /// @brief Get pointer to the player's armor, or NULL
  /// @return player's armor or NULL
  Armor *getArmor();

  /// @brief Remove an item from the inventory
  /// @param[in] item an item
  /// @return 1 on success, 0 on failure
  int removeItem(Weapon *item);

  /// @brief Use an item
  /// @param[in] item an item or NULL to use a random item
  /// @todo implement or deprecate
  int useItem(Weapon *item = NULL);

  /// @brief Return a random item from the inventory
  Weapon* getRandomItem();

  /// @brief Check if item \a item is in inventory
  /// @return true if item is in inventory, false otherwise
  bool checkItem(Weapon* item);

  /// @brief return the list of items
  LiList<Weapon>* getItems();

  /// @brief Return the list of stackables
  LiList<Stackable>* getStackables();

  /// @brief Increase number of given stackable by one
  /// @param [in] type the type of stackable to increase
  /// @return number of stackables after operation
  int addStackable(Stackable::stackableType_e type);

  /// @brief Decrease number of given stackable by one
  /// @param [in] type the type of stackable to decrease
  /// @return number of stackables after operation
  int removeStackable(Stackable::stackableType_e type);

  /// @brief Set number of given stackable to \a cnt
  /// @param [in] type the type of stackable to set
  /// @param [in] cnt amount to set
  /// @return number of stackables after operation
  int setStackable(Stackable::stackableType_e type, int cnt);

  /// @brief Return the umber of stackables of a given type
  /// @param [in] type the type of stackable
  /// @return number of stackables of type \a type
  int getStackable(Stackable::stackableType_e type);

  /// @brief Use a stackable of a given type
  /// @param [in] type the type of stackable
  /// @return 1 on success, 0 on failure
  int useStackable(Stackable::stackableType_e type);

  /// @brief Add gold
  /// @param[in] gold an amount of gold to add
  void addGold(int gold);

  /// @brief Subtract some gold
  /// @param[in] gold the amount of gold to remove
  /// @returns 1 on success, 0 on failure
  bool subGold(int gold);

  /// @brief Set the amount of gold
  /// @param[in] gold the amount of gold to set
  void setGold(int gold);

  /// @brief Return the amount of gold currently held
  /// @return total gold
  int  getGold();

  /// @brief Return total value of mood modifier from items in inventory
  int getTotalMoodChange();

};

#endif
