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

#include "armor.h"
#include "armor_seed.cpp"
#include <stdlib.h>
#include <math.h>

Armor::Armor(Logger *log): Item(log) {
    m_log = log;
    m_log->debug("Generating random armor");

    int base_idx = rand() % classSize();
    m_log->debug("base index: %d", base_idx);
    armorclass_t baseclass = armorclasses[base_idx];
    m_log->debug("got baseclass name %s", baseclass.name);

    int rrun = CModLikelyhoodBase;
    int idx[CMaxMods] = {-1};
    int n_idx = 0;

    // get material
    int mat_idx = rand() % matSize();

    // get mods
    while (((rand() % CMaxRand) < rrun) && n_idx < CMaxMods) {
        bool got_idx;

        do {
        got_idx = true;
        idx[n_idx] = rand() % modSize();
        for (int i = 0; i < n_idx; i++) {
            if (idx[i] == idx[n_idx]) {
            got_idx = false;
            break;
            }
        }
        } while (!got_idx);
        n_idx++;
        rrun -= CModLikelyhoodInc;
    }

    m_log->debug("n_idx: %d", n_idx);
    m_health = CDefaultHealth;
    m_maxDef = baseclass.defense;
    m_mood_effect = baseclass.mood;
    strncpy(this->name, baseclass.name, MAX_ITEM_NAME);

    for (int i = 0; i < n_idx; i++) {
        if (idx[i] < 0) break;
        m_log->debug("mod index: %d", idx[i]);
        m_maxDef += modifiers[idx[i]].defense_mod;
        m_mood_effect += modifiers[idx[i]].mood_mod;
        char tmp[MAX_ITEM_NAME];
        strncpy(tmp, this->name, MAX_ITEM_NAME);
        snprintf(this->name, MAX_ITEM_NAME, "%s %s %s", modifiers[idx[i]].name, materials[mat_idx].name, tmp);
    }

    // value sanity checks
    if (m_maxDef < 0) m_maxDef = 0;

    // get item value
    calcValue();

    snprintf(this->repr_str, MAX_REPR_LEN, "%s %s",
                baseclass.plural ? "Some" : startsWithVowel(this->name) ? "An" : "A", name);
    m_log->debug("created random armor");
    logStats();
}

Armor::~Armor() {
    m_log->debug("Armor: destroy");
}

void Armor::logStats() {
  m_log->debug("Weapon \"%s\", max def: %d, health: %d, mood: %+d, value: %d", name, m_maxDef, m_health, m_mood_effect, m_value);
}

void Armor::calcValue() {
  // value depends on factors damage + mood_effect + health
  int base_value = CGoldPerDefense * m_maxDef;
  int mood_mod = (int)((double)m_mood_effect / 10.0);
  double health_mod = (double)getState() / 100.0;  // percentage to subtract from value based on item health

  m_value = (base_value + mood_mod) * health_mod;

  m_log->debug("Calculated armor value: %d (base: %d, mood mod: %d, health mod: %f%%)", m_value, base_value, mood_mod, health_mod);
}

void Armor::improve(int mod) {
    m_maxDef += mod;
}

void Armor::repair(int mod) {
    m_health += mod;
    if (m_health > CDefaultHealth) {
        m_health = CDefaultHealth;
    } else if (m_health < 0) {
        m_health = 0;
    }
}

int Armor::damage(int mod) {
    m_health -= mod;
    if (m_health < 0) {
        m_health = 0;
    }
    return m_health;
}

int Armor::def() {
    // calculate actual defense value depending on max and health
    double p = (double)m_health / 100.0;
    double d = (double)m_maxDef * p;
    int def = round(d);
    m_log->debug("Armor: effectiveness: %02f, max defense: %d, actual defense: %02f, rounded: %d",
        p, m_maxDef, d, def);

    return def;
}

int Armor::Defense() {
    return def();
}

int Armor::use() {
    int health_change = CDefaultItemHealthLoss;

    if (m_health <= 0) {
        // broken armor does not defend
        return 0;
    }

    int defense = def();

    if (damage(health_change) == 0) {
        m_log->debug("armor broke while using");
    }

    return (defense > 0) ? defense : 0;
}

char *Armor::represent() {
    return repr_str;
}