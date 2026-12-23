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
#include "textField.h"

char CColorEnd[] = "\033[0m";

textcolor_e nextColor(textcolor_e color) {
  switch(color) {
    case EUnderlined: return EBlack; break;
    case EBlack: return ERed; break;
    case ERed: return EGreen; break;
    case EGreen: return EYellow; break;
    case EYellow: return EBlue; break;
    case EBlue: return EPurple; break;
    case EPurple: return ECyan; break;
    case ECyan: return EWhite; break;
    case EWhite: return EBlack; break;
    default: break;
  }
  return EUnderlined;
}

TextField::TextField(Logger *log, unsigned int maxlen, textcolor_e color = EBlue, const char* name = "TextField") {

    m_log = log;
    memcpy(m_name, name, sizeof(m_name));
    m_highlight = false;
    m_width = maxlen;
    m_highlightColor = color;
    setHighlightColor(m_highlightColor);

    clear();
}

TextField::~TextField() {
  m_log->debug("%s: destroy", m_name);
}

logline_t* TextField::line(unsigned int idx) {
    if (idx >= UI_MAX_HEIGHT) {
        m_log->debug("%s: nonexistent line requested! (idx %d of %d)", m_name, idx, UI_MAX_HEIGHT);
        return nullptr;
    }
    return &m_lines[idx];
}

unsigned int TextField::lines() {
    return m_nLines;
}

// this fn is an issue:
// to make a "next()" fn work, i need to know the current val.
// but i don't want to... it is so clean an nice to just have the string...
void TextField::nextHighlightColor() {
  m_highlightColor = nextColor(m_highlightColor);
  setHighlightColor(m_highlightColor);
}

void TextField::setHighlightColor(textcolor_e color) {
  m_highlightColor = color;
  snprintf(m_highlightStart, CHighlightWidth, "\033[0;%dm", color);
}

char* TextField::highlightStart() {
  m_log->debug("%s: highlight color: %d, highlight start str: %s", m_name, m_highlightColor, m_highlightStart);
  return m_highlightStart;
}

char* TextField::highlightEnd() {
  return CColorEnd;
}

void TextField::removeLastLine() {
    m_log->debug("%s: Removing line %d", m_name, m_nLines -1);
    memset(m_lines[m_nLines-- -1].line, '\0', UI_MAX_TEXT_LEN);
}

void TextField::clear() {
    // clear entire field
    m_log->debug("%s: Clearing field", m_name);
    memset(m_lines, 0, sizeof(logline_t) * UI_MAX_HEIGHT);
    m_nLines = 0;
}

void TextField::highlight(bool en) {

    if (en) {
        // nothing to do
    } else {
        m_log->debug("%s: removing highlight in previous lines (0 to %d)", m_name, m_nLines);

        for (unsigned int idx = 0; idx < m_nLines; idx++) {
            logline_t *line = &m_lines[idx];

            // remove highlight
            if (!strstr(line->line, highlightEnd())) {
                m_log->debug("(%d) not removing highlight if there is none to begin with...", idx);
                continue;
            }

            size_t startpos = strlen(highlightStart());
            size_t len = strlen(line->line) - startpos - strlen(highlightEnd());

            memmove(&line->line[0], &line->line[startpos], len);
            line->line[len] = '\0';
            line->len = strlen(line->line);
            line->displayLen = line->len;

            m_log->debug("line: %s", line->line);
        }
    }
    m_highlight = en;
}

void TextField::addLine(const char* line) {

  m_log->debug("%s: Adding logLine (%d) w/ len %d: %s", m_name, m_nLines, strlen(line), line);

  if (strlen(line) > (m_width -1)) {
    char lines[CMaxSplitLines][UI_MAX_TEXT_LEN] = {'\0'};
    unsigned int len = m_width - 1;
    int n = CMaxSplitLines;

    splitLine(line, lines, len, &n);
    for (int i = 0; i < n; i++) {
      addLine(lines[i]);
    }
    return;
  }

  char l[UI_MAX_TEXT_LEN] = {'\0'};
  if (m_highlight) {
    // surround line with color prompt
    snprintf(l, UI_MAX_TEXT_LEN, "%s%s%s", highlightStart(), line, highlightEnd());
    m_log->debug("%s: Adding highlight to line: %s",  m_name,l);
  } else {
    memcpy(l, line, UI_MAX_TEXT_LEN);
  }

  if (m_nLines >= UI_MAX_HEIGHT) {
    m_nLines = UI_MAX_HEIGHT - 1;
    // move all lines one up
    m_log->debug("%s: scrolling", m_name);
    for (int i = 1; i < UI_MAX_HEIGHT; i++) {
      memmove((void*)&m_lines[i - 1], (void*)&m_lines[i], sizeof(logline_t));
    }
  }

  m_lines[m_nLines].displayLen = strlen(line);
  m_lines[m_nLines].len = strlen(l);
  memcpy(m_lines[m_nLines++].line, l, UI_MAX_TEXT_LEN);

  m_log->debug("%s: added line %d: {line: \"%*.*s...\", len: %d, displayLen: %d}",
    m_name, m_nLines-1, 10, 10, l,
    m_lines[m_nLines-1].len, m_lines[m_nLines-1].displayLen);
}

void TextField::splitLine(const char *line, char lines[][UI_MAX_TEXT_LEN], unsigned int len, int *n) {

  m_log->debug("preparing processing line of len %d: %s", strlen(line), line);
  char outlines[CMaxSplitLines][UI_MAX_BUF_LEN] = {'\0'};

  sprintf(outlines[0], "%s", line);
  int idx = 0;
  char *t;

  m_log->debug("processing line of len %d: %s", strlen(outlines[0]), outlines[0]);

  while (strlen(outlines[idx]) >= len) {
    m_log->debug("line %d exceeds max width: %d of %d: %s",
                  idx, strlen(outlines[idx]), len, outlines[idx]);
    t = &outlines[idx][len];
    while (*t != ' ') {
      t--;
    }

    // t should now point to last white space before max name len
    for (unsigned int i = len; i >= 0; i--) {
      if (t == &outlines[idx][i]) {
        m_log->debug("found cut point at char %d", i);
        outlines[idx][i] = '\0';
        strncat(outlines[idx + 1], &outlines[idx][i + 1], UI_MAX_TEXT_LEN);
        idx++;
        break;
      }
    }
  }

  // copy to lines and set n
  for (int i = 0; i <= idx; i++) {
    memcpy(lines[i], outlines[i], len);
  }
  *n = ++idx;
}