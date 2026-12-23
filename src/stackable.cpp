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
#include "stackable.h"

bool operator==(const Stackable& lhs, const Stackable& rhs) {
  return (lhs.m_type == rhs.m_type);
}

Stackable::Stackable(Logger *log, const char *name) {
  m_log = log;
  m_cnt = 0;
  m_owner = NULL;
  m_mod = 0;
  m_type = Stackable::ENone;
  strncpy(m_name, name, sizeof(m_name));
  memset(m_repr, '\0', sizeof(m_repr));

  m_log->debug("Created stackable");
}

Stackable::~Stackable() {
  m_log->debug("destroyed stackable");
}

int Stackable::add() {
  m_cnt++;
  return m_cnt;
}

int Stackable::add(int cnt) {
  m_cnt += cnt;
  return m_cnt;
}

int Stackable::sub() {
  if (--m_cnt < 0) m_cnt = 0;
  return m_cnt;
}

int Stackable::set(int cnt) {
  m_cnt = cnt;
  return m_cnt;
}

int Stackable::getCnt() {
  return m_cnt;
}

char* Stackable::getName() {
  return m_name;
}

Stackable::stackableType_e Stackable::getType() {
  return m_type;
}

int Stackable::getMod() {
  return m_mod;
}
