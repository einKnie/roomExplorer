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

char TextField::CHighlightStart[] = COLOR_BLUE;
char TextField::CHighlightStop[] = "\033[0m";


TextField::TextField(Logger *log, unsigned int maxlen) {

    m_log = log;
    m_highlight = false;
    m_width = maxlen;

    clear();
}

TextField::~TextField() {
  m_log->debug("TextField: destroy");
}

logline_t* TextField::line(unsigned int idx) {
    if (idx >= UI_MAX_HEIGHT) {
        m_log->debug("TextField: nonexistant line requested! (idx %d of %d)", idx, UI_MAX_HEIGHT);
        return nullptr;
    }
    return &m_lines[idx];
}

unsigned int TextField::lines() {
    return m_nLines;
}



void TextField::removeLine(unsigned int idx) {

    // move all following lines one up
    if (idx < m_nLines - 1) {
        m_log->debug("TextField: removing logline idx %d of %d", idx, m_nLines);
        for (unsigned int i = idx+1; i < m_nLines; i++) {
            memmove((void*)&m_lines[i - 1], (void*)&m_lines[i], sizeof(logline_t));
        }
    } else if (idx > m_nLines) {
      m_log->debug("Textfield: not removing nonexistant line (%d of %d)", idx, m_nLines);
      return;
    }

    memset(m_lines[m_nLines--].line, '\0', UI_MAX_TEXT_LEN);
}

void TextField::clear() {
    // clear entire field
    memset(m_lines, 0, sizeof(logline_t) * UI_MAX_HEIGHT);
    m_nLines = 0;
}

void TextField::highlight(bool en) {

    if (en) {
        // nothing to do
    } else {
        m_log->debug("TextField: removing highlight in previous lines (0 to %d)", m_nLines);

        for (unsigned int idx = 0; idx < m_nLines; idx++) {
            logline_t *line = &m_lines[idx];

            // remove highlight
            if (!strstr(line->line, CHighlightStart)) {
                m_log->debug("(%d) not removing highlight if there is none to begin with...", idx);
                continue;
            }

            size_t startpos = strlen(CHighlightStart);
            size_t len = strlen(line->line) - startpos - strlen(CHighlightStop);

            m_log->debug("startpos: %d, new len: %d", startpos, len);

            memmove(&line->line[0], &line->line[startpos], len);
            line->line[len] = '\0';
            line->len = strlen(line->line);
            line->displayLen = line->len;

            m_log->debug("");
        }
    }
    m_highlight = en;
}

void TextField::addLine(const char* line) {

  m_log->debug("TextField: Adding logLine w/ len %d: %s", strlen(line), line);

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
    snprintf(l, UI_MAX_TEXT_LEN, "%s%s%s", CHighlightStart, line, CHighlightStop);
    m_log->debug("TextField: Adding highlight to line: %s", l);
  } else {
    memcpy(l, line, UI_MAX_TEXT_LEN);
  }

  if (m_nLines >= UI_MAX_HEIGHT) {
    m_nLines = UI_MAX_HEIGHT - 1;
    // move all lines one up
    for (int i = 1; i < UI_MAX_HEIGHT; i++) {
      memmove((void*)&m_lines[i - 1], (void*)&m_lines[i], sizeof(logline_t));
    }
  }

  m_lines[m_nLines].displayLen = strlen(line);
  m_lines[m_nLines].len = strlen(l);
  memcpy(m_lines[m_nLines++].line, l, UI_MAX_TEXT_LEN);

  m_log->debug("TextField: added line %d: {line: \"%*.*s...\", len: %d, displayLen: %d}",
    m_nLines-1, 10, 10, l,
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