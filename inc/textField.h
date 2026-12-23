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
#ifndef _TEXT_FIELD_H_
#define _TEXT_FIELD_H_

#include "log.h"
#include "room.h"

// not used anymore, but keeping them here for reference
// #define COLOR_BLACK "\033[0;30m"
// #define COLOR_RED "\033[0;31m"
// #define COLOR_GREEN "\033[0;32m"
// #define COLOR_YELLOW "\033[0;33m"
// #define COLOR_BLUE "\033[0;34m"
// #define COLOR_PURPLE "\033[0;35m"
// #define COLOR_CYAN "\033[0;36m"
// #define COLOR_WHITE "\033[0;37m"
// #define COLOR_END "\033[0m"

typedef enum {
    EUnderlined = 4,
    EBlack = 30,
    ERed = 31,
    EGreen = 32,
    EYellow = 33,
    EBlue = 34,
    EPurple = 35,
    ECyan = 36,
    EWhite = 37,
} textcolor_e;

#define UI_MAX_BUF_LEN 500
#define UI_MAX_TEXT_LEN 100
#define UI_MAX_LOG_LEN 80
#define UI_MAX_HEIGHT 20


/// @brief Single line in textfield
///
/// supports formatting through len vs displayLen fields
/// len is the actual length of the string, displayLen the printed length
typedef struct {
  char line[UI_MAX_TEXT_LEN];
  size_t len;
  size_t displayLen;
} logline_t;


/// @brief Text field abstraction supporting highlighting
class TextField {

private:

    static const int CMaxSplitLines           = 10;   ///< max number of lines to split long text into
    static const int CHighlightWidth          = 10;   ///< chars needed for color highlight

    Logger *m_log;
    char *m_name[MAX_TEXT_LEN];

    unsigned int m_width;   ///< max line length
    bool m_highlight;       ///< text highlighting switch

    unsigned int m_nLines;                              ///< number of lines
    logline_t m_lines[UI_MAX_HEIGHT] = {0}; ///< lines

    textcolor_e m_highlightColor;
    char m_highlightStart[CHighlightWidth];             ///< highlight color prompt

    void splitLine(const char *line, char lines[][UI_MAX_TEXT_LEN], unsigned int len, int *n);

    /// @brief get reference to color start prompt
    char* highlightStart();

    /// @breif get reference to color end prompt
    char* highlightEnd();

public:

    TextField(Logger *log, unsigned int maxlen, textcolor_e color, const char* name);

    ~TextField();

    /// @brief retrieve line at index
    logline_t *line(unsigned int idx);

    /// @ get number of loglines total
    unsigned int lines();

    /// @brief Add a line
    /// @param[in] line the line to add
    /// @note if the max number of lines is reached, the text scrolls
    /// @note the line is split into multiple lines if too long
    /// @note if highlighting is active, color prompts are inserted automatically
    void addLine(const char* line);

    /// @brief remove a line
    void removeLastLine();

    /// @brief Clean the field
    void clear();

    /// @brief Set highlighting
    /// @param [in] en enable
    /// @note en=true to enable highlighting for upcoming lines, en=false to remove highlighting from existing lines
    void highlight(bool en);

    /// @brief Set the highlight color or format
    ///
    /// Generates a new
    /// @param [in] color
    void setHighlightColor(textcolor_e color);

    void nextHighlightColor();

};

#endif // _TEXT_FIELD_H_
