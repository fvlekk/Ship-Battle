#include "../include/board.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

// pour alignement avec Unicode symbols / emoji
#include <locale>
#include <codecvt>
#include <cwchar>

using namespace std;

// ---------- Board class implementation ----------

Board::Board() {//
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = '.';
}

bool Board::isValidPosition(int row, int col) const {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

//verifier si il y a un bateau a cote
bool Board::isNearShip(int r, int c) const {
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int nr = r + dr, nc = c + dc;
            if (isValidPosition(nr, nc) && grid[nr][nc] == 'S') return true;
        }
    }
    return false;
}

bool Board::placeShip(int row, int col, int size, bool horizontal) {
    //verifier si le bateau est dans les limites
    if (horizontal) {
        if (col + size > SIZE) return false;
    } else {
        if (row + size > SIZE) return false;
    }

    // verifier si la position est valide et pas de bateau adjacent
    for (int i = 0; i < size; i++) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;
        if (!isValidPosition(r, c) || grid[r][c] != '.') return false;
        if (isNearShip(r, c)) return false;
    }

    // place
    for (int i = 0; i < size; i++) {
        if (horizontal) {
            grid[row][col + i] = 'S';
        } else {
            grid[row + i][col] = 'S';
        }
    }
        return true;
        
}

bool Board::attack(int row, int col, bool& shipSunk) {
    shipSunk = false;

    if (!isValidPosition(row, col)) return false;

    // deja attaque
    if (grid[row][col] == 'H' || grid[row][col] == 'M' || grid[row][col] == 'D') {
        return false;
    }

    // miss
    if (grid[row][col] == '.') {
        grid[row][col] = 'M';
        return false;
    }

    // hit
    if (grid[row][col] == 'S') {
        grid[row][col] = 'H';

        vector<pair<int, int>> shipCells;
        findShipCells(row, col, shipCells);
        // verifier si le bateau est coule/detruit
        if (isShipSunk(shipCells)) {
            for (auto& cell : shipCells) {
                grid[cell.first][cell.second] = 'D';
            }
            shipSunk = true;
        }
        return true;
    }

    return false;
}
// trouver toutes les cellules d'un bateau a partir d'une cellule touchee (utiliser pour gerer coule/ destruction)
void Board::findShipCells(int row, int col, vector<pair<int, int>>& shipCells) {
    for (auto& cell : shipCells) {
        if (cell.first == row && cell.second == col) return;
    }

    shipCells.push_back({row, col});

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (auto& dir : directions) {//
        int r = row + dir[0];
        int c = col + dir[1];
        if (isValidPosition(r, c) && (grid[r][c] == 'S' || grid[r][c] == 'H')) {
            findShipCells(r, c, shipCells);
        }
    }
}
// verifier si toutes les cellules d'un bateau sont touchees (pour couler/detruire)
bool Board::isShipSunk(const vector<pair<int, int>>& shipCells) const {
    for (auto& cell : shipCells) {
        if (grid[cell.first][cell.second] == 'S') return false;
    }
    return true;
}
// obtenir le contenu d'une cellule specifique
char Board::getCell(int row, int col) const {
    if (isValidPosition(row, col)) return grid[row][col];
    return ' ';
}
// verifier si il reste des bateaux non coules
bool Board::hasShipsLeft() const {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 'S') return true;
        }
    }
    return false;
}
//-----------------------------affichage-----------------------------
// affichege du premier plateau
void Board::print(bool showShips) const {
    auto sym = [&](char cell) -> string {
        if (!showShips && cell == 'S') return "~";
        switch (cell) {
            case '.': return "~";
            case 'M': return "\033[34m•\033[0m";
            case 'H': return "\033[31mX\033[0m";
            case 'D': return "🟥";
            case 'S': return "\033[32m■\033[0m";
            default:  return string(1, cell);
        }
    };

    // indice colonnes 0-9
    cout << "     ";
    for (int j = 0; j < SIZE; j++) cout << j << "   ";
    cout << "\n";

    cout << "   +";
    for (int j = 0; j < SIZE; j++) cout << "---+";
    cout << "\n";

    for (int i = 0; i < SIZE; i++) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < SIZE; j++) cout << " " << sym(grid[i][j]) << " |";
        cout << "\n";

        cout << "   +";
        for (int j = 0; j < SIZE; j++) cout << "---+";
        cout << "\n";
    }

    cout << "Legend: ~ water   \033[34m•\033[0m miss   \033[31mX\033[0m hit   \033[31m■\033[0m destroyed";
    if (showShips) cout << "   \033[32m■\033[0m ship";
    cout << "\n";
}

static std::string stripAnsi(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ) {
        if (s[i] == '\033' && i + 1 < s.size() && s[i + 1] == '[') {
            i += 2;
            while (i < s.size() && !(s[i] >= '@' && s[i] <= '~')) i++;
            if (i < s.size()) i++; 
        } else {
            out.push_back(s[i]);
            i++;
        }
    }
    return out;
}

static bool isEmojiLike(wchar_t wc) {
    return
        (wc >= 0x1F300 && wc <= 0x1FAFF) || // most modern emoji blocks
        (wc >= 0x2600  && wc <= 0x27BF)  || // misc symbols / dingbats
        (wc >= 0xFE00  && wc <= 0xFE0F);    // variation selectors
}

static int displayWidthUTF8(const std::string& utf8) {
    static std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    std::wstring ws;
    try {
        ws = conv.from_bytes(utf8);
    } catch (...) {
        return (int)utf8.size(); 
    }

    int width = 0;
    for (wchar_t wc : ws) {
        if (wc >= 0xFE00 && wc <= 0xFE0F) continue;

        if (isEmojiLike(wc)) {
            width += 2;
            continue;
        }

        int w = wcwidth(wc);
        if (w < 0) w = 1;
        width += w;
    }
    return width;
}

static size_t visibleLen(const std::string& s) {
    return (size_t)displayWidthUTF8(stripAnsi(s));
}

static std::string padRightVisible(const std::string& s, size_t width) {
    size_t v = visibleLen(s);
    if (v >= width) return s;
    return s + std::string(width - v, ' ');
}
static std::vector<std::string> renderBoardLines(const Board& b, bool showShips) {
    using namespace std;

    auto sym = [&](char cell) -> string {
        if (!showShips && cell == 'S') return "~";
        switch (cell) {
            case '.': return "~";
            case 'M': return "\033[34m•\033[0m";
            case 'H': return "\033[31mX\033[0m";
            case 'D': return "\033[31m■\033[0m";
            case 'S': return "\033[32m■\033[0m";
            default:  return string(1, cell);
        }
    };

    vector<string> lines;

    // Column header 0-9
    {
        ostringstream oss;
        oss << "     ";
        for (int j = 0; j < Board::SIZE; j++) oss << j << "   ";
        lines.push_back(oss.str());
    }

    // Top border
    {
        ostringstream oss;
        oss << "   +";
        for (int j = 0; j < Board::SIZE; j++) oss << "---+";
        lines.push_back(oss.str());
    }

    // Rows
    for (int i = 0; i < Board::SIZE; i++) {
        ostringstream row;
        row << setw(2) << i << " |";
        for (int j = 0; j < Board::SIZE; j++) {
            row << " " << sym(b.getCell(i, j)) << " |";
        }
        lines.push_back(row.str());

        ostringstream sep;
        sep << "   +";
        for (int j = 0; j < Board::SIZE; j++) sep << "---+";
        lines.push_back(sep.str());
    }

    return lines;
}

void printBoardsSideBySide(const Board& left, bool leftShowShips,
                           const Board& right, bool rightShowShips) {
    using namespace std;

    auto L = renderBoardLines(left, leftShowShips);
    auto R = renderBoardLines(right, rightShowShips);

    const string gap = "      ";
    const string mid = "||";

    size_t leftWidth = 0;
    for (auto& s : L) leftWidth = max(leftWidth, visibleLen(s));

    size_t n = max(L.size(), R.size());
    for (size_t i = 0; i < n; i++) {
        string ls = (i < L.size()) ? L[i] : "";
        string rs = (i < R.size()) ? R[i] : "";
        cout << padRightVisible(ls, leftWidth) << gap << mid << gap << rs << "\n";
    }

    cout << "\nLegend: ~ water   \033[34m•\033[0m miss   \033[31mX\033[0m hit   \033[31m■\033[0m destroyed"
         << "   \033[32m■\033[0m ship (only on your board)\n";
}

void printShip(int msPerLine) {
    const char* lines[] = {
R"(                                                                                                                                  _.)",
R"(                                                                                                                            _.--"' |)",
R"(                                                                                                                      _.--"'       |)",
R"(                                                                                                                _.--"'      _..,.  |)",
R"(                                                                                                          _.--"'            .==; '.|)",
R"(                                                                                                    _.--"'                     :   |'.)",
R"(                                                                                              _.--"'                            ;  |  '.)",
R"(                                                                                        _.--"'                                  :  |    '.)",
R"(                                                                                  _.--"'                                         ; |      '.)",
R"(                                                                            _.--"'                         _.                    : |        '.)",
R"(                                                                      _.--"'                         _.--^"  :                   q I     --mmm--)",
R"(                                                                _.--"'                              ;      _,.;_                 |_I____._\___/___._.__)",
R"(                                                          _.--"'                                    :_.--^"   :_]                |______|     ==" " "_|')",
R"(                                                  |__.--"'                                           ;         ;|                |;I H| |_______'(|)|)",
R"(                                         .   | :                                                :     _   :|                |:I_H|_|______[ '._|    _.---.______)",
R"(                                         I   | ;             ,    \                    \         ;__ [_]___;                |||____________| '_|    \|   ;""         |)",
R"(                       ______.---._    __I  /|:        \     ;\    \                \      ,d.-^'|| '-.b.     ___       L| I|  |"  |   |_[_|_X__[|___:_,.-^>_.---.______             /|)",
R"(;                          "":"|'|/    _\I_/_|;         \    :/\ __nm__            _nm   _d______||______b.__EEEE3       | I|__| m |___|__H_____|_ m__|'^|"  \|  ;""                //|)",
R"(;      ______.---._<^-.,_____;___|]__\|__I___|] .--_____nm____; |_dHH|_|.-      |dHH|_|,-======''==_===;===|====|______|_I|__|_W_|___|__H_____^__W__|__|____|___:___,.--._nnn__m__//_o)",
R"(\         "":   |/ "|  |   __ m ___ .d88b. H|| |_|-|-|-|-  H*''|  .mmmmmmmm^^" '|m[]H"m""""""|   |_| []  [_]   /*  *  * * * * *|_|'"7 | *  *   *   *   *  *  *  *  *  *     .V.    ;)",
R"(\__,.,_n_m_;___|]_I|_[|__[__]W_____'Y88P'_H|_|_|_|_|_|_|_|_|__H&[]|^MMMM^______|W__H%$&$__I_____ -'________.-'                | | /  |                                     ^(8)-  ;)",
R"( \   H  * * *  * *  * *  *  * *  * * * * * * * *  *  *  *  *  *   *   *  *  *  *                                                                              *  *  *   *  *       :)",
R"(  \ _|_H_|_                                         ___________________________________________________________________________________                     [Matzec]              ;)",
R"(   \____________________________________________________________________________________________________________________________________________________________________________')",
R"()",
R"(                                              ________  __    __   __       _______       _______       __  ___________  ___________  ___       _______  )",
R"(                                             /"       )/" |  | "\ |" \     |   __ "\     |   _  "\     /""\("     _   ")("     _   ")|"  |     /"     "| )",
R"(                                            (:   \___/(:  (__)  :)||  |    (. |__) :)    (. |_)  :)   /    \)__/  \\__/  )__/  \\__/ ||  |    (: ______) )",
R"(                                             \___  \   \/      \/ |:  |    |:  ____/     |:     \/   /' /\  \  \\_ /        \\_ /    |:  |     \/    |   )",
R"(                                              __/  \\  //  __  \\ |.  |    (|  /         (|  _  \\  //  __'  \ |.  |        |.  |     \  |___  // ___)_  )",
R"(                                             /" \   :)(:  (  )  :)/\  |\  /|__/ \        |: |_)  :)/   /  \\  \\:  |        \:  |    ( \_|:  \(:      "| )",
R"(                                            (_______/  \__|  |__/(__\_|_)(_______)       (_______/(___/    \___)\__|         \__|     \_______)\_______)  )"
    };

    for (const char* line : lines) {
        std::cout << line << '\n';
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerLine));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(600));
    std::cout << std::flush;
}
void printLogo(std::ostream& out) {
    out << R"( (                                                     
 )\ )    )               (            )    )  (        
(()/( ( /( (           ( )\     )  ( /( ( /(  )\   (   
 /(_)))\()))\  `  )    )((_) ( /(  )\()))\())((_) ))\
(_)) ((_)\((_) /(/(   ((_)_  )(_))(_))/(_))/  _  /((_) 
/ __|| |(_)(_)((_)_\   | _ )((_)_ | |_ | |_  | |(_))   
\__ \| ' \ | || '_ \)  | _ \/ _` ||  _||  _| | |/ -_)  
|___/|_||_||_|| .__/   |___/\__,_| \__| \__| |_|\___|  
)";
cout <<"\n";
}

void printLogo() { printLogo(std::cout); }

void printWithLeftPadding(const std::string& text, int spaces) {
    std::string pad(spaces, ' ');
    std::cout << pad;
    for (char c : text) {
        std::cout << c;
        if (c == '\n') std::cout << pad;
    }
    cout<<"\n";
}

void printLogoPadded(int spaces) {
    std::ostringstream buffer;
    printLogo(buffer);                 
    printWithLeftPadding(buffer.str(), spaces);
}


    



/*
void printBanner(int msPerLine ) {
    const char* lines[] = {
R"(#############################################################################)",
R"(#(@@@@)                    (#########)                   (@@@@@@@@(@@@@@@@@@#)",
R"(#@@@@@@)___                 (####)~~~   /\                ~~(@@@@@@@(@@@@@@@#)",
R"(#@@@@@@@@@@)                 ~~~~      /::~-__               ~~~(@@@@@@@@)~~#)",
R"(#@@@)~~~~~~                           /::::::/\                  ~~(@@@@)   #)",
R"(#~~~                              O  /::::::/::~--,                 ~~~~    #)",
R"(#                                 | /:::::/::::::/{                         #)",
R"(#                 |\              |/::::/::::::/:::|                        #)",
R"(#                |:/~\           ||:::/:::::/::::::|                        #)",
R"(#               |,/:::\          ||/'::: /::::::::::|                       #)",
R"(#              |#__--~~\        |'#::,,/::::::::: __|   ,,'`,               #)",
R"(#             |__# :::::\       |-#"":::::::__--~~::| ,'     ',     ,,      #)",
R"(#,    ,,     |____#~~~--\,'',.  |_#____---~~:::::::::|         ',','  ',    #)",
R"(# '.,'  '.,,'|::::##~~~--\    `,||#|::::::_____----~~~|         ,,,     '.''#)",
R"(#____________'----###__:::\_____||#|--~~~~::::: ____--~______,,''___________#)",
R"(#^^^  ^^^^^   |#######\~~~^^O, | ### __-----~~~~_____########'  ^^^^  ^^^   #)",
R"(#,^^^^^','^^^^,|#########\_||\__O###~_######___###########;' ^^^^  ^^^   ^^ #)",
R"(#^^/\/^^^^/\/\^^|#######################################;'/\/\/^^^/\/^^^/\/^#)",
R"(#   /\/\/\/\/\  /\|####################################'      /\/\/\/\/\    #)",
R"(#\/\/\     /\/\/\  /\/\/\/\    /\/\/\/\/\   /\/\/\    /\/\/\/\      /\/\/\/\#)",
R"(#spb\/\/\    /\/\/\/\    /\/\/\/\    /\/\/\/\   /\/\/\/\    /\/\/\/\/\      #)",
R"(#############################################################################)"
    };

    for (const char* line : lines) {
        std::cout << line << '\n';
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerLine));
    }
    std::cout << std::flush;
}
void printShip(int msPerLine ) {
    const char* lines[] = {
R"(                                     |__)",
R"(                                     |\/)",
R"(                                     ---)",
R"(                                     / | [)",
R"(                              !      | |||)",
R"(                            _/|     _/|-++')",
R"(                        +  +--|    |--|--|_ |-)",
R"(                     { /|__|  |/\__|  |--- |||__/)",
R"(                    +---------------___[}-_===_.'____                 /\)",
R"(                ____`-' ||___-{]_| _[}-  |     |_[___\==--            \/   _)",
R"( __..._____--==/___]_|__|_____________________________[___\==--____,------' .7)",
R"(|                                                                     BB-61/)",
R"( \_________________________________________________________________________|)"
    };

    for (const char* line : lines) {
        std::cout << line << '\n';
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerLine));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << std::flush;
}

                                                                                                             
                                                                                                                                  _.
                                                                                                                            _.--"' |
                                                                                                                      _.--"'       |
                                                                                                                _.--"'      _..,.  |
                                                                                                          _.--"'            .==; '.|
                                                                                                    _.--"'                     :   |'.
                                                                                              _.--"'                            ;  |  '.
                                                                                        _.--"'                                  :  |    '.
                                                                                  _.--"'                                         ; |      '.
                                                                            _.--"'                         _.                    : |        '.
                                                                      _.--"'                         _.--^"  :                   q I     --mmm--
                                                                _.--"'                              ;      _,.;_                 |_I____._\___/___._.__
                                                          _.--"'                                    :_.--^"   :_]                |______|     ==" " "_|'
                                                  |__.--"'                                           ;         ;|                |;I H| |_______'(|)|
                                         .   | :                                                :     _   :|                |:I_H|_|______[ '._|    _.---.______
                                         I   | ;             ,    \                    \         ;__ [_]___;                |||____________| '_|    \|   ;""         |
                       ______.---._    __I  /|:        \     ;\    \                \      ,d.-^'|| '-.b.     ___       L| I|  |"  |   |_[_|_X__[|___:_,.-^>_.---.______             /|
;                          "":"|'|/    _\I_/_|;         \    :/\ __nm__            _nm   _d______||______b.__EEEE3       | I|__| m |___|__H_____|_ m__|'^|"  \|  ;""                //|
;      ______.---._<^-.,_____;___|]__\|__I___|] .--_____nm____; |_dHH|_|.-      |dHH|_|,-======''==_===;===|====|______|_I|__|_W_|___|__H_____^__W__|__|____|___:___,.--._nnn__m__//_o
\         "":   |/ "|  |   __ m ___ .d88b. H|| |_|-|-|-|-  H*''|  .mmmmmmmm^^" '|m[]H"m""""""|   |_| []  [_]   /*  *  * * * * *|_|'"7 | *  *   *   *   *  *  *  *  *  *     .V.    ;
\__,.,_n_m_;___|]_I|_[|__[__]W_____'Y88P'_H|_|_|_|_|_|_|_|_|__H&[]|^MMMM^______|W__H%$&$__I_____ -'________.-'                | | /  |                                     ^(8)-  ;
 \   H  * * *  * *  * *  *  * *  * * * * * * * *  *  *  *  *  *   *   *  *  *  *                                                                              *  *  *   *  *       :
  \ _|_H_|_                                         ___________________________________________________________________________________                     [Matzec]              ;
   \____________________________________________________________________________________________________________________________________________________________________________'

                                              ________  __    __   __       _______       _______       __  ___________  ___________  ___       _______  
                                             /"       )/" |  | "\ |" \     |   __ "\     |   _  "\     /""\("     _   ")("     _   ")|"  |     /"     "| 
                                            (:   \___/(:  (__)  :)||  |    (. |__) :)    (. |_)  :)   /    \)__/  \\__/  )__/  \\__/ ||  |    (: ______) 
                                             \___  \   \/      \/ |:  |    |:  ____/     |:     \/   /' /\  \  \\_ /        \\_ /    |:  |     \/    |   
                                              __/  \\  //  __  \\ |.  |    (|  /         (|  _  \\  //  __'  \ |.  |        |.  |     \  |___  // ___)_  
                                             /" \   :)(:  (  )  :)/\  |\  /|__/ \        |: |_)  :)/   /  \\  \\:  |        \:  |    ( \_|:  \(:      "| 
                                            (_______/  \__|  |__/(__\_|_)(_______)       (_______/(___/    \___)\__|         \__|     \_______)\_______) 

*/
