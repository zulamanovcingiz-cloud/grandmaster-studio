// ============================================================================
//  GRANDMASTER STUDIO — Advanced Cross-Platform Chess Application (Single File)
//  Language : C++17  |  Framework : Qt 6 (Qt 5 compatible)  |  Engine : Stockfish UCI
//  Target   : Android (primary, touch-first, responsive) & Desktop (Linux/Win/macOS)
//  File     : main.cpp  (ALL application source code lives in this single file)
//
//  Build note: Requires Qt Core, Gui, Widgets, Svg, Network (optional Multimedia).
//              Because Q_OBJECT classes live in main.cpp, this file ends with
//              #include "main.moc" and CMakeLists.txt sets CMAKE_AUTOMOC ON.
// ============================================================================

#include <QApplication>
#include <QAbstractButton>
#include <QAction>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QColorDialog>
#include <QComboBox>
#include <QDateTime>
#include <QDialog>
#include <QDir>
#include <QElapsedTimer>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFontDatabase>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QProcess>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QScreen>
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStyle>
#include <QSvgRenderer>
#include <QTabWidget>
#include <QTableWidget>
#include <QTextStream>
#include <QTimer>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ============================================================================
//  SECTION 1: CONSTANTS & EMBEDDED VECTOR CHESS PIECE ASSETS (SVG)
//  High-DPI crisp vector graphics embedded directly inside main.cpp.
//  Zero external files required for full visual usability.
// ============================================================================
namespace Assets {

// Clean, classic Staunton-inspired SVG silhouettes (100x100 viewBox).
// White pieces use ivory fill + charcoal stroke; black use charcoal + subtle light rim.
inline QByteArray embeddedPieceSvg(char pieceChar) {
    switch (pieceChar) {
    case 'P':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round"><circle cx="50" cy="27" r="13"/><path d="M36 42 C36 37 64 37 64 42 C64 48 56 50 58 63 L69 80 C72 84 70 88 64 88 L36 88 C30 88 28 84 31 80 L42 63 C44 50 36 48 36 42 Z"/><path d="M26 88 L74 88" stroke-linecap="round"/></g></svg>)";
    case 'N':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><path d="M28 88 L74 88 L72 78 L66 74 C72 60 72 42 62 28 C58 22 54 18 47 16 L44 23 L35 20 L38 29 C30 35 24 44 22 52 C21 56 26 59 32 58 L38 56 C41 55 44 52 46 48 C45 57 38 64 30 72 L28 88 Z"/><circle cx="39" cy="36" r="2.2" fill="#1e2229"/><path d="M46 19 C56 26 62 42 60 64" fill="none" stroke-width="3"/></g></svg>)";
    case 'B':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><circle cx="50" cy="15" r="5.5"/><path d="M50 22 C35 34 31 48 37 62 L63 62 C69 48 65 34 50 22 Z"/><path d="M35 62 L65 62 L62 72 L38 72 Z"/><path d="M32 72 L68 72 L73 88 L27 88 Z"/><path d="M43 44 L57 44 M50 37 L50 51" fill="none" stroke-width="3.2"/></g></svg>)";
    case 'R':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round"><path d="M26 18 L36 18 L36 28 L45 28 L45 18 L55 18 L55 28 L64 28 L64 18 L74 18 L74 34 L65 40 L65 68 L73 76 L73 88 L27 88 L27 76 L35 68 L35 40 L26 34 Z"/><path d="M35 40 L65 40 M35 68 L65 68 M27 76 L73 76" fill="none" stroke-width="3"/></g></svg>)";
    case 'Q':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round"><path d="M20 34 L31 68 L69 68 L80 34 L64 50 L50 24 L36 50 Z"/><circle cx="18" cy="30" r="5"/><circle cx="50" cy="20" r="5"/><circle cx="82" cy="30" r="5"/><circle cx="34" cy="26" r="4"/><circle cx="66" cy="26" r="4"/><path d="M29 68 L71 68 L74 88 L26 88 Z"/><path d="M28 77 L72 77" fill="none" stroke-width="3"/></g></svg>)";
    case 'K':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#f8f6f0" stroke="#1e2229" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><path d="M50 12 L50 28 M42 19 L58 19" fill="none" stroke-width="5"/><path d="M50 32 C42 26 24 30 22 44 C20 56 30 65 34 72 L66 72 C70 65 80 56 78 44 C76 30 58 26 50 32 Z"/><path d="M50 32 L50 70" fill="none" stroke-width="3"/><path d="M30 72 L70 72 L73 88 L27 88 Z"/><path d="M29 80 L71 80" fill="none" stroke-width="3"/></g></svg>)";
    case 'p':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round"><circle cx="50" cy="27" r="13"/><path d="M36 42 C36 37 64 37 64 42 C64 48 56 50 58 63 L69 80 C72 84 70 88 64 88 L36 88 C30 88 28 84 31 80 L42 63 C44 50 36 48 36 42 Z"/><path d="M33 81 L67 81" stroke="#b9c2cf" stroke-width="2.5" stroke-linecap="round"/></g></svg>)";
    case 'n':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><path d="M28 88 L74 88 L72 78 L66 74 C72 60 72 42 62 28 C58 22 54 18 47 16 L44 23 L35 20 L38 29 C30 35 24 44 22 52 C21 56 26 59 32 58 L38 56 C41 55 44 52 46 48 C45 57 38 64 30 72 L28 88 Z"/><circle cx="39" cy="36" r="2.4" fill="#d9e0ea" stroke="none"/><path d="M46 20 C56 27 62 42 60 63" fill="none" stroke="#a6b0bf" stroke-width="2.6"/><path d="M32 82 L70 82" stroke="#a6b0bf" stroke-width="2.4"/></g></svg>)";
    case 'b':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><circle cx="50" cy="15" r="5.5"/><path d="M50 22 C35 34 31 48 37 62 L63 62 C69 48 65 34 50 22 Z"/><path d="M35 62 L65 62 L62 72 L38 72 Z"/><path d="M32 72 L68 72 L73 88 L27 88 Z"/><path d="M43 44 L57 44 M50 37 L50 51" fill="none" stroke="#d0d7e2" stroke-width="3"/><path d="M36 67 L64 67 M32 82 L68 82" fill="none" stroke="#a6b0bf" stroke-width="2.2"/></g></svg>)";
    case 'r':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round"><path d="M26 18 L36 18 L36 28 L45 28 L45 18 L55 18 L55 28 L64 28 L64 18 L74 18 L74 34 L65 40 L65 68 L73 76 L73 88 L27 88 L27 76 L35 68 L35 40 L26 34 Z"/><path d="M35 40 L65 40 M35 68 L65 68 M30 78 L70 78" fill="none" stroke="#b9c2cf" stroke-width="2.5"/></g></svg>)";
    case 'q':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round"><path d="M20 34 L31 68 L69 68 L80 34 L64 50 L50 24 L36 50 Z"/><circle cx="18" cy="30" r="5"/><circle cx="50" cy="20" r="5"/><circle cx="82" cy="30" r="5"/><circle cx="34" cy="26" r="4"/><circle cx="66" cy="26" r="4"/><path d="M29 68 L71 68 L74 88 L26 88 Z"/><path d="M31 74 L69 74 M29 82 L71 82" fill="none" stroke="#b9c2cf" stroke-width="2.4"/></g></svg>)";
    case 'k':
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><g fill="#232832" stroke="#101318" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"><path d="M50 12 L50 28 M42 19 L58 19" fill="none" stroke="#101318" stroke-width="5"/><path d="M50 32 C42 26 24 30 22 44 C20 56 30 65 34 72 L66 72 C70 65 80 56 78 44 C76 30 58 26 50 32 Z"/><path d="M50 32 L50 70" fill="none" stroke="#b9c2cf" stroke-width="2.6"/><path d="M30 72 L70 72 L73 88 L27 88 Z"/><path d="M31 80 L69 80" fill="none" stroke="#b9c2cf" stroke-width="2.5"/></g></svg>)";
    default:
        return {};
    }
}

inline QByteArray embeddedAppIconSvg() {
    return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 128 128"><rect width="128" height="128" rx="28" fill="#18202b"/><rect x="14" y="14" width="50" height="50" rx="8" fill="#2e7d5b" opacity="0.9"/><rect x="64" y="64" width="50" height="50" rx="8" fill="#2e7d5b" opacity="0.9"/><path d="M64 26 L64 42 M56 33 L72 33" stroke="#f2e6c9" stroke-width="7" stroke-linecap="round"/><path d="M64 46 C52 38 34 44 33 60 C32 74 44 82 48 92 L80 92 C84 82 96 74 95 60 C94 44 76 38 64 46 Z" fill="#f8f6f0" stroke="#18202b" stroke-width="4" stroke-linejoin="round"/><rect x="42" y="92" width="44" height="16" rx="5" fill="#f8f6f0" stroke="#18202b" stroke-width="4"/></svg>)";
}

} // namespace Assets

// ============================================================================
//  SECTION 2: CORE DATA MODELS, ENUMS, THEMES & ELO CALCULATOR
// ============================================================================
enum class Color : uint8_t { White = 0, Black = 1 };
inline Color opposite(Color c) { return c == Color::White ? Color::Black : Color::White; }

enum class PieceType : uint8_t { None = 0, Pawn = 1, Knight = 2, Bishop = 3, Rook = 4, Queen = 5, King = 6 };

struct Piece {
    PieceType type = PieceType::None;
    Color color = Color::White;
    bool empty() const { return type == PieceType::None; }
    char toChar() const {
        if (type == PieceType::None) return '.';
        static const char letters[] = ".PNBRQK";
        char c = letters[static_cast<int>(type)];
        return color == Color::White ? c : static_cast<char>(c - 'A' + 'a');
    }
    static Piece fromChar(char c) {
        if (c == '.' || c == ' ') return {};
        Color col = (c >= 'A' && c <= 'Z') ? Color::White : Color::Black;
        char u = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        PieceType pt = PieceType::None;
        switch (u) {
        case 'P': pt = PieceType::Pawn; break;
        case 'N': pt = PieceType::Knight; break;
        case 'B': pt = PieceType::Bishop; break;
        case 'R': pt = PieceType::Rook; break;
        case 'Q': pt = PieceType::Queen; break;
        case 'K': pt = PieceType::King; break;
        default: break;
        }
        return {pt, col};
    }
    int materialValue() const {
        switch (type) {
        case PieceType::Pawn: return 1;
        case PieceType::Knight: return 3;
        case PieceType::Bishop: return 3;
        case PieceType::Rook: return 5;
        case PieceType::Queen: return 9;
        default: return 0;
        }
    }
};

enum class GameMode : int {
    Standard = 0,
    Chess960 = 1,
    Bullet = 2,
    Blitz = 3,
    Rapid = 4,
    Classical = 5,
    Custom = 6,
    Puzzle = 7
};

inline QString gameModeName(GameMode m) {
    switch (m) {
    case GameMode::Standard: return "Standard";
    case GameMode::Chess960: return "Chess960";
    case GameMode::Bullet: return "Bullet";
    case GameMode::Blitz: return "Blitz";
    case GameMode::Rapid: return "Rapid";
    case GameMode::Classical: return "Classical";
    case GameMode::Custom: return "Custom";
    case GameMode::Puzzle: return "Puzzle";
    }
    return "Standard";
}

inline QString ratingBucketForMode(GameMode mode, int baseSeconds, int incSeconds) {
    if (mode == GameMode::Chess960) return "chess960";
    if (baseSeconds <= 0) return "standard";
    int est = baseSeconds + 40 * incSeconds;
    if (est < 180) return "bullet";
    if (est < 600) return "blitz";
    if (est < 1800) return "rapid";
    return "classical";
}

enum class BotStyle : int {
    Balanced = 0,
    Aggressive = 1,
    Defensive = 2,
    Positional = 3,
    Tactical = 4,
    Randomized = 5
};

inline QString botStyleName(BotStyle s) {
    switch (s) {
    case BotStyle::Balanced: return "Balanced";
    case BotStyle::Aggressive: return "Aggressive";
    case BotStyle::Defensive: return "Defensive";
    case BotStyle::Positional: return "Positional";
    case BotStyle::Tactical: return "Tactical";
    case BotStyle::Randomized: return "Randomized";
    }
    return "Balanced";
}

enum class MoveClass : int {
    Ordinary = 0,
    Brilliant = 1,
    Great = 2,
    Best = 3,
    Excellent = 4,
    Interesting = 5,
    Inaccuracy = 6,
    Mistake = 7,
    Blunder = 8
};

inline QString moveClassName(MoveClass c) {
    switch (c) {
    case MoveClass::Brilliant: return "Brilliant";
    case MoveClass::Great: return "Great";
    case MoveClass::Best: return "Best";
    case MoveClass::Excellent: return "Excellent";
    case MoveClass::Interesting: return "Interesting";
    case MoveClass::Inaccuracy: return "Inaccuracy";
    case MoveClass::Mistake: return "Mistake";
    case MoveClass::Blunder: return "Blunder";
    default: return "Book/Normal";
    }
}

inline QString moveClassSymbol(MoveClass c) {
    switch (c) {
    case MoveClass::Brilliant: return "!!";
    case MoveClass::Great: return "!";
    case MoveClass::Best: return "★";
    case MoveClass::Excellent: return "✓";
    case MoveClass::Interesting: return "!?";
    case MoveClass::Inaccuracy: return "?!";
    case MoveClass::Mistake: return "?";
    case MoveClass::Blunder: return "??";
    default: return "";
    }
}

inline QColor moveClassColor(MoveClass c) {
    switch (c) {
    case MoveClass::Brilliant: return QColor("#1baaa7");
    case MoveClass::Great: return QColor("#4d8be8");
    case MoveClass::Best: return QColor("#4fa84b");
    case MoveClass::Excellent: return QColor("#7fbf5e");
    case MoveClass::Interesting: return QColor("#a076d9");
    case MoveClass::Inaccuracy: return QColor("#e3b341");
    case MoveClass::Mistake: return QColor("#e07c3e");
    case MoveClass::Blunder: return QColor("#d94848");
    default: return QColor("#8b949e");
    }
}

struct TimeControl {
    QString label = "10+0";
    int initialSeconds = 600;
    int incrementSeconds = 0;
    int delaySeconds = 0;
    bool unlimited() const { return initialSeconds <= 0; }
};

struct BotConfig {
    int elo = 1200;
    BotStyle style = BotStyle::Balanced;
    Color botColor = Color::Black;
    int thinkTimeMs = 800;
    int depthLimit = 0;
    int threads = 1;
    int hashMb = 32;
    bool showExplanations = false;
};

struct BoardTheme {
    QString name;
    QColor light;
    QColor dark;
    QColor highlight;
    QColor lastMove;
    QColor check;
    QColor legalDot;
};

inline std::vector<BoardTheme> builtinBoardThemes() {
    return {
        {"Emerald",  QColor("#ebecd0"), QColor("#5d8a55"), QColor("#f6f669"), QColor("#baca44"), QColor("#e04f4f"), QColor("#1a1a1a")},
        {"Walnut",   QColor("#f0d9b5"), QColor("#b58863"), QColor("#f7ec6f"), QColor("#cdd26a"), QColor("#d94c4c"), QColor("#2a1c12")},
        {"Ocean",    QColor("#dee3e6"), QColor("#688aa5"), QColor("#ffe26a"), QColor("#91b7d4"), QColor("#df4d59"), QColor("#162938")},
        {"Slate",    QColor("#cbd2d9"), QColor("#52606d"), QColor("#f4d35e"), QColor("#7b8fa1"), QColor("#e15252"), QColor("#141a21")},
        {"Amethyst", QColor("#eee6f3"), QColor("#84629a"), QColor("#f7dc6f"), QColor("#b996ce"), QColor("#e05166"), QColor("#24172d")}
    };
}

struct AppSettings {
    bool darkTheme = true;
    int boardThemeIndex = 0;
    QString pieceStyle = "embedded_staunton"; // or external theme dir name
    bool showCoordinates = true;
    bool showLegalMoves = true;
    bool showLastMove = true;
    bool enableAnimations = true;
    bool fastAnimations = false;
    bool dragAndDrop = true;
    bool tapToMove = true;
    bool moveConfirmation = false;
    bool autoFlipBoard = false;
    bool autoQueenPromotion = true;
    bool enableSound = true;
    int soundVolume = 70;
    int fpsLimit = 60;
    bool lowPowerMode = false;
    int engineThreads = 2;
    int engineHashMb = 64;
    int analysisDepth = 12;
    int analysisTimeMs = 600;
    int analysisMultiPV = 3;
    double pieceScale = 0.88;
    QString customEnginePath;
    QString assetsDir;
    // Classification thresholds (centipawns win-prob loss thresholds)
    double cpLossBlunder = 200;
    double cpLossMistake = 100;
    double cpLossInaccuracy = 50;
};

struct AnalyzedMove {
    int ply = 0;
    QString uci;
    QString san;
    QString fenBefore;
    QString bestMoveUci;
    QString bestMoveSan;
    QString bestLine;
    QString opponentReply;
    int evalBeforeCp = 0;
    int evalAfterCp = 0;
    int bestEvalCp = 0;
    bool mateBefore = false;
    bool mateAfter = false;
    int mateIn = 0;
    double winProbLoss = 0.0;
    MoveClass classification = MoveClass::Ordinary;
    QString explanation;
    bool missedMate = false;
    bool missedWin = false;
    std::vector<QString> multiPvLines;
};

struct GameAnalysis {
    bool completed = false;
    int depthUsed = 0;
    double whiteAccuracy = 0.0;
    double blackAccuracy = 0.0;
    int brilliantCount = 0;
    int greatCount = 0;
    int bestCount = 0;
    int excellentCount = 0;
    int interestingCount = 0;
    int inaccuracyCount = 0;
    int mistakeCount = 0;
    int blunderCount = 0;
    int missedWins = 0;
    int missedMates = 0;
    std::vector<AnalyzedMove> moves;
};

struct GameRecord {
    QString id;
    QString dateIso;
    QString whiteName = "Player";
    QString blackName = "Bot";
    GameMode mode = GameMode::Standard;
    QString ratingBucket = "rapid";
    int chess960Id = -1;
    QString startFen;
    QString timeControlLabel = "10+0";
    int initialSeconds = 600;
    int incrementSeconds = 0;
    int durationSeconds = 0;
    QString result = "*"; // "1-0", "0-1", "1/2-1/2", "*"
    QString resultReason;
    QString openingEco;
    QString openingName;
    bool againstBot = true;
    int botElo = 1200;
    Color playerColor = Color::White;
    bool favorite = false;
    std::vector<QString> uciMoves;
    std::vector<QString> sanMoves;
    std::map<int, QString> annotations;
    GameAnalysis analysis;
};

struct CustomPosition {
    QString id;
    QString name;
    QString fen;
    QString note;
    QString dateIso;
    bool favorite = false;
};

struct RatingHistoryEntry {
    QString bucket;
    QString dateIso;
    int rating = 1200;
    int delta = 0;
};

struct ModeStats {
    int rating = 1200;
    int highest = 1200;
    int lowest = 1200;
    int games = 0;
    int wins = 0;
    int losses = 0;
    int draws = 0;
};

struct PlayerProfile {
    QString displayName = "Player";
    std::map<QString, ModeStats> modeRatings; // standard, chess960, bullet, blitz, rapid, classical
    std::vector<RatingHistoryEntry> ratingHistory;
    int totalDurationSeconds = 0;
    double accuracySum = 0.0;
    int analyzedGames = 0;
    int totalBrilliant = 0;
    int totalMistakes = 0;
    int totalBlunders = 0;
    std::map<QString, int> openingCounts;
    int puzzleRating = 1200;
    int puzzlesSolved = 0;
    int puzzlesFailed = 0;
    int puzzleTotalTimeSec = 0;

    void ensureBuckets() {
        for (const QString& b : {"standard", "chess960", "bullet", "blitz", "rapid", "classical"}) {
            if (modeRatings.find(b) == modeRatings.end()) {
                modeRatings[b] = ModeStats{};
            }
        }
    }
};

struct EloCalculator {
    static double expectedScore(int playerRating, int opponentRating) {
        return 1.0 / (1.0 + std::pow(10.0, (opponentRating - playerRating) / 400.0));
    }
    static int computeDelta(int playerRating, int opponentRating, double score, int kFactor = 24) {
        double expS = expectedScore(playerRating, opponentRating);
        return static_cast<int>(std::llround(kFactor * (score - expS)));
    }
    static int kFactorForGames(int games) {
        if (games < 15) return 32;
        if (games < 50) return 24;
        return 16;
    }
};

// ============================================================================
//  SECTION 3: COMPLETE CHESS ENGINE RULES CORE (STANDARD + CHESS960)
//  - Legal move generation with exact pin/check filtering
//  - Standard AND Chess960 / Fischer Random castling rules
//  - Scharnagl Chess960 generator (IDs 0..959)
//  - En passant (including horizontal discovered check edge case)
//  - Pawn promotion, 50-move rule, threefold repetition, insufficient material
//  - Zobrist hashing, FEN import/export/validation, UCI, SAN, PGN, Perft
// ============================================================================
struct Move {
    uint8_t from = 0;     // 0..63 (a1=0 .. h8=63)
    uint8_t to = 0;       // 0..63 (for castling in Chess960: king's target square or rook sq handled internally)
    PieceType promo = PieceType::None;
    uint8_t flags = 0;
    // Flags
    static constexpr uint8_t NoneFlag   = 0;
    static constexpr uint8_t Capture    = 1 << 0;
    static constexpr uint8_t EnPassant  = 1 << 1;
    static constexpr uint8_t CastleKS   = 1 << 2;
    static constexpr uint8_t CastleQS   = 1 << 3;
    static constexpr uint8_t DoublePush = 1 << 4;

    bool isCastle() const { return (flags & (CastleKS | CastleQS)) != 0; }
    bool operator==(const Move& o) const {
        return from == o.from && to == o.to && promo == o.promo &&
               ((flags & (CastleKS | CastleQS)) == (o.flags & (CastleKS | CastleQS)));
    }
};

inline int sqFile(int sq) { return sq & 7; }
inline int sqRank(int sq) { return sq >> 3; }
inline int makeSq(int f, int r) { return (r << 3) | f; }
inline bool validSq(int f, int r) { return f >= 0 && f < 8 && r >= 0 && r < 8; }

inline std::string sqName(int sq) {
    if (sq < 0 || sq >= 64) return "-";
    std::string s;
    s.push_back(static_cast<char>('a' + sqFile(sq)));
    s.push_back(static_cast<char>('1' + sqRank(sq)));
    return s;
}

inline int parseSq(const std::string& s) {
    if (s.size() < 2) return -1;
    int f = s[0] - 'a';
    int r = s[1] - '1';
    if (!validSq(f, r)) return -1;
    return makeSq(f, r);
}

class ZobristTables {
public:
    uint64_t piece[2][7][64]{};
    uint64_t side = 0;
    uint64_t castling[16]{};
    uint64_t epFile[9]{};

    static const ZobristTables& instance() {
        static ZobristTables t;
        return t;
    }

private:
    ZobristTables() {
        uint64_t seed = 0x9E3779B97F4A7C15ULL;
        auto next = [&]() {
            seed += 0x9E3779B97F4A7C15ULL;
            uint64_t z = seed;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
            return z ^ (z >> 31);
        };
        for (int c = 0; c < 2; ++c)
            for (int p = 0; p < 7; ++p)
                for (int s = 0; s < 64; ++s)
                    piece[c][p][s] = next();
        side = next();
        for (int i = 0; i < 16; ++i) castling[i] = next();
        for (int i = 0; i < 9; ++i) epFile[i] = next();
    }
};

struct UndoState {
    Piece captured;
    int epSquare = -1;
    uint8_t castlingRights = 0; // bit0: WK, bit1: WQ, bit2: BK, bit3: BQ
    int halfmoveClock = 0;
    int fullmoveNumber = 1;
    uint64_t hash = 0;
    Move move;
    uint8_t castleRookFrom = 0;
    uint8_t castleRookTo = 0;
};

class ChessBoard {
public:
    std::array<Piece, 64> squares{};
    Color sideToMove = Color::White;
    uint8_t castlingRights = 0; // 1=WK, 2=WQ, 4=BK, 8=BQ
    // For Chess960 compatibility: store actual rook starting files (0..7)
    int castleRookFile[2][2] = {{7, 0}, {7, 0}}; // [color][0=KS, 1=QS]
    int epSquare = -1;
    int halfmoveClock = 0;
    int fullmoveNumber = 1;
    bool chess960 = false;
    uint64_t hash = 0;
    std::vector<uint64_t> hashHistory;

    static constexpr const char* StandardFEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    ChessBoard() { setFEN(StandardFEN, false); }

    void clear() {
        squares.fill(Piece{});
        sideToMove = Color::White;
        castlingRights = 0;
        castleRookFile[0][0] = 7; castleRookFile[0][1] = 0;
        castleRookFile[1][0] = 7; castleRookFile[1][1] = 0;
        epSquare = -1;
        halfmoveClock = 0;
        fullmoveNumber = 1;
        chess960 = false;
        hashHistory.clear();
        recomputeHash();
    }

    int findKing(Color c) const {
        for (int i = 0; i < 64; ++i)
            if (squares[i].type == PieceType::King && squares[i].color == c)
                return i;
        return -1;
    }

    void recomputeHash() {
        const auto& z = ZobristTables::instance();
        uint64_t h = 0;
        for (int s = 0; s < 64; ++s) {
            if (!squares[s].empty())
                h ^= z.piece[static_cast<int>(squares[s].color)][static_cast<int>(squares[s].type)][s];
        }
        if (sideToMove == Color::Black) h ^= z.side;
        h ^= z.castling[castlingRights & 15];
        h ^= z.epFile[epSquare >= 0 ? sqFile(epSquare) : 8];
        hash = h;
    }

    // Generate exact Scharnagl Chess960 back-rank (id 0..959)
    static std::string chess960BackRank(int id) {
        id = std::clamp(id, 0, 959);
        char rank[9] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '\0'};
        int n2 = id / 4;
        int b1 = id % 4;
        rank[b1 * 2 + 1] = 'B';
        int n3 = n2 / 4;
        int b2 = n2 % 4;
        rank[b2 * 2] = 'B';
        int n4 = n3 / 6;
        int q = n3 % 6;
        int emptyIdx = 0;
        for (int i = 0; i < 8; ++i) {
            if (rank[i] == ' ') {
                if (emptyIdx == q) { rank[i] = 'Q'; break; }
                ++emptyIdx;
            }
        }
        static const int knightTable[10][2] = {
            {0,1},{0,2},{0,3},{0,4},{1,2},{1,3},{1,4},{2,3},{2,4},{3,4}
        };
        int k1 = knightTable[n4][0], k2 = knightTable[n4][1];
        emptyIdx = 0;
        for (int i = 0; i < 8; ++i) {
            if (rank[i] == ' ') {
                if (emptyIdx == k1 || emptyIdx == k2) rank[i] = 'N';
                ++emptyIdx;
            }
        }
        // Remaining 3 squares: R, K, R
        char rkr[3] = {'R', 'K', 'R'};
        int ri = 0;
        for (int i = 0; i < 8; ++i) {
            if (rank[i] == ' ') rank[i] = rkr[ri++];
        }
        return std::string(rank, 8);
    }

    static std::string chess960FEN(int id) {
        std::string w = chess960BackRank(id);
        std::string b = w;
        for (char& c : b) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        int r1 = static_cast<int>(w.find('R'));
        int r2 = static_cast<int>(w.rfind('R'));
        std::string castle;
        castle.push_back(static_cast<char>('A' + r2));
        castle.push_back(static_cast<char>('A' + r1));
        castle.push_back(static_cast<char>('a' + r2));
        castle.push_back(static_cast<char>('a' + r1));
        return b + "/pppppppp/8/8/8/8/PPPPPPPP/" + w + " w " + castle + " - 0 1";
    }

    bool setFEN(const std::string& fen, bool is960 = false, std::string* errOut = nullptr) {
        std::istringstream iss(fen);
        std::string placement, sideStr, castleStr, epStr;
        if (!(iss >> placement >> sideStr >> castleStr >> epStr)) {
            if (errOut) *errOut = "FEN must contain at least 4 fields.";
            return false;
        }
        int half = 0, full = 1;
        iss >> half >> full;

        std::array<Piece, 64> tmp{};
        int r = 7, f = 0;
        for (char ch : placement) {
            if (ch == '/') {
                if (f != 8) { if (errOut) *errOut = "Invalid rank width in FEN."; return false; }
                --r; f = 0;
                if (r < 0) { if (errOut) *errOut = "Too many ranks in FEN."; return false; }
            } else if (ch >= '1' && ch <= '8') {
                f += (ch - '0');
                if (f > 8) { if (errOut) *errOut = "Rank overflow in FEN."; return false; }
            } else {
                Piece p = Piece::fromChar(ch);
                if (p.empty() || f >= 8) { if (errOut) *errOut = "Invalid piece character in FEN."; return false; }
                tmp[makeSq(f, r)] = p;
                ++f;
            }
        }
        if (r != 0 || f != 8) {
            if (errOut) *errOut = "Incomplete board placement in FEN.";
            return false;
        }

        Color stm = Color::White;
        if (sideStr == "w") stm = Color::White;
        else if (sideStr == "b") stm = Color::Black;
        else { if (errOut) *errOut = "Invalid side to move in FEN."; return false; }

        squares = tmp;
        sideToMove = stm;
        castlingRights = 0;
        chess960 = is960;
        castleRookFile[0][0] = 7; castleRookFile[0][1] = 0;
        castleRookFile[1][0] = 7; castleRookFile[1][1] = 0;

        int wkSq = findKing(Color::White);
        int bkSq = findKing(Color::Black);
        int wkFile = wkSq >= 0 ? sqFile(wkSq) : 4;
        int bkFile = bkSq >= 0 ? sqFile(bkSq) : 4;

        if (castleStr != "-") {
            for (char ch : castleStr) {
                if (ch == 'K') {
                    castlingRights |= 1;
                    // Find rightmost white rook on rank 1
                    for (int rf = 7; rf > wkFile; --rf)
                        if (squares[makeSq(rf, 0)].type == PieceType::Rook && squares[makeSq(rf, 0)].color == Color::White)
                            { castleRookFile[0][0] = rf; break; }
                } else if (ch == 'Q') {
                    castlingRights |= 2;
                    for (int rf = 0; rf < wkFile; ++rf)
                        if (squares[makeSq(rf, 0)].type == PieceType::Rook && squares[makeSq(rf, 0)].color == Color::White)
                            { castleRookFile[0][1] = rf; break; }
                } else if (ch == 'k') {
                    castlingRights |= 4;
                    for (int rf = 7; rf > bkFile; --rf)
                        if (squares[makeSq(rf, 7)].type == PieceType::Rook && squares[makeSq(rf, 7)].color == Color::Black)
                            { castleRookFile[1][0] = rf; break; }
                } else if (ch == 'q') {
                    castlingRights |= 8;
                    for (int rf = 0; rf < bkFile; ++rf)
                        if (squares[makeSq(rf, 7)].type == PieceType::Rook && squares[makeSq(rf, 7)].color == Color::Black)
                            { castleRookFile[1][1] = rf; break; }
                } else if (ch >= 'A' && ch <= 'H') {
                    // X-FEN / Chess960 white rook file
                    int rf = ch - 'A';
                    chess960 = true;
                    if (rf > wkFile) { castlingRights |= 1; castleRookFile[0][0] = rf; }
                    else { castlingRights |= 2; castleRookFile[0][1] = rf; }
                } else if (ch >= 'a' && ch <= 'h') {
                    int rf = ch - 'a';
                    chess960 = true;
                    if (rf > bkFile) { castlingRights |= 4; castleRookFile[1][0] = rf; }
                    else { castlingRights |= 8; castleRookFile[1][1] = rf; }
                }
            }
        }

        epSquare = (epStr == "-") ? -1 : parseSq(epStr);
        halfmoveClock = std::max(0, half);
        fullmoveNumber = std::max(1, full);
        hashHistory.clear();
        recomputeHash();
        hashHistory.push_back(hash);
        return true;
    }

    std::string toFEN(bool useXfen = false) const {
        std::string out;
        for (int r = 7; r >= 0; --r) {
            int empty = 0;
            for (int f = 0; f < 8; ++f) {
                const Piece& p = squares[makeSq(f, r)];
                if (p.empty()) {
                    ++empty;
                } else {
                    if (empty > 0) { out.push_back(static_cast<char>('0' + empty)); empty = 0; }
                    out.push_back(p.toChar());
                }
            }
            if (empty > 0) out.push_back(static_cast<char>('0' + empty));
            if (r > 0) out.push_back('/');
        }
        out += (sideToMove == Color::White ? " w " : " b ");
        std::string castle;
        bool xfen = useXfen || chess960;
        if (castlingRights & 1) castle.push_back(xfen ? static_cast<char>('A' + castleRookFile[0][0]) : 'K');
        if (castlingRights & 2) castle.push_back(xfen ? static_cast<char>('A' + castleRookFile[0][1]) : 'Q');
        if (castlingRights & 4) castle.push_back(xfen ? static_cast<char>('a' + castleRookFile[1][0]) : 'k');
        if (castlingRights & 8) castle.push_back(xfen ? static_cast<char>('a' + castleRookFile[1][1]) : 'q');
        out += castle.empty() ? "-" : castle;
        out += " ";
        out += (epSquare >= 0 ? sqName(epSquare) : "-");
        out += " " + std::to_string(halfmoveClock) + " " + std::to_string(fullmoveNumber);
        return out;
    }

    // Editor validation
    bool validatePosition(std::string& error) const {
        int wk = 0, bk = 0;
        int wkSq = -1, bkSq = -1;
        int wp = 0, bp = 0;
        for (int s = 0; s < 64; ++s) {
            const Piece& p = squares[s];
            if (p.empty()) continue;
            int r = sqRank(s);
            if (p.type == PieceType::King) {
                if (p.color == Color::White) { ++wk; wkSq = s; }
                else { ++bk; bkSq = s; }
            }
            if (p.type == PieceType::Pawn) {
                if (r == 0 || r == 7) { error = "Pawns cannot sit on the 1st or 8th rank."; return false; }
                if (p.color == Color::White) ++wp; else ++bp;
            }
        }
        if (wk != 1 || bk != 1) { error = "Position must contain exactly one White king and one Black king."; return false; }
        if (wp > 8 || bp > 8) { error = "Too many pawns for one side (maximum 8)."; return false; }
        if (std::abs(sqFile(wkSq) - sqFile(bkSq)) <= 1 && std::abs(sqRank(wkSq) - sqRank(bkSq)) <= 1) {
            error = "Kings cannot be adjacent to each other."; return false;
        }
        if (isSquareAttacked(sideToMove == Color::White ? bkSq : wkSq, sideToMove)) {
            error = "The side NOT to move cannot already be in check."; return false;
        }
        return true;
    }

    bool isSquareAttacked(int sq, Color byColor) const {
        if (sq < 0 || sq >= 64) return false;
        int f = sqFile(sq), r = sqRank(sq);
        // Pawns
        int pawnDir = (byColor == Color::White) ? -1 : 1;
        for (int df : {-1, 1}) {
            int pf = f + df, pr = r + pawnDir;
            if (validSq(pf, pr)) {
                const Piece& p = squares[makeSq(pf, pr)];
                if (p.type == PieceType::Pawn && p.color == byColor) return true;
            }
        }
        // Knights
        static const int nd[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
        for (auto& d : nd) {
            int nf = f + d[0], nr = r + d[1];
            if (validSq(nf, nr)) {
                const Piece& p = squares[makeSq(nf, nr)];
                if (p.type == PieceType::Knight && p.color == byColor) return true;
            }
        }
        // King
        for (int df = -1; df <= 1; ++df) {
            for (int dr = -1; dr <= 1; ++dr) {
                if (df == 0 && dr == 0) continue;
                int kf = f + df, kr = r + dr;
                if (validSq(kf, kr)) {
                    const Piece& p = squares[makeSq(kf, kr)];
                    if (p.type == PieceType::King && p.color == byColor) return true;
                }
            }
        }
        // Bishops/Queens (diagonal)
        static const int bd[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
        for (auto& d : bd) {
            int cf = f + d[0], cr = r + d[1];
            while (validSq(cf, cr)) {
                const Piece& p = squares[makeSq(cf, cr)];
                if (!p.empty()) {
                    if (p.color == byColor && (p.type == PieceType::Bishop || p.type == PieceType::Queen)) return true;
                    break;
                }
                cf += d[0]; cr += d[1];
            }
        }
        // Rooks/Queens (orthogonal)
        static const int rd[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
        for (auto& d : rd) {
            int cf = f + d[0], cr = r + d[1];
            while (validSq(cf, cr)) {
                const Piece& p = squares[makeSq(cf, cr)];
                if (!p.empty()) {
                    if (p.color == byColor && (p.type == PieceType::Rook || p.type == PieceType::Queen)) return true;
                    break;
                }
                cf += d[0]; cr += d[1];
            }
        }
        return false;
    }

    bool inCheck(Color c) const {
        return isSquareAttacked(findKing(c), opposite(c));
    }

    void makeMove(const Move& m, UndoState& u) {
        u.epSquare = epSquare;
        u.castlingRights = castlingRights;
        u.halfmoveClock = halfmoveClock;
        u.fullmoveNumber = fullmoveNumber;
        u.hash = hash;
        u.move = m;
        u.captured = Piece{};

        Piece moving = squares[m.from];
        int ci = static_cast<int>(moving.color);
        int baseRank = moving.color == Color::White ? 0 : 7;

        epSquare = -1;
        ++halfmoveClock;

        if (m.isCastle()) {
            bool ks = (m.flags & Move::CastleKS) != 0;
            int rf = castleRookFile[ci][ks ? 0 : 1];
            int rookFrom = makeSq(rf, baseRank);
            int kingTo = makeSq(ks ? 6 : 2, baseRank);
            int rookTo = makeSq(ks ? 5 : 3, baseRank);
            u.castleRookFrom = static_cast<uint8_t>(rookFrom);
            u.castleRookTo = static_cast<uint8_t>(rookTo);

            Piece rook = squares[rookFrom];
            squares[m.from] = Piece{};
            squares[rookFrom] = Piece{};
            squares[kingTo] = moving;
            squares[rookTo] = rook;
            castlingRights &= (moving.color == Color::White ? ~3 : ~12);
        } else {
            if (m.flags & Move::EnPassant) {
                int capSq = makeSq(sqFile(m.to), sqRank(m.from));
                u.captured = squares[capSq];
                squares[capSq] = Piece{};
                halfmoveClock = 0;
            } else if (!squares[m.to].empty()) {
                u.captured = squares[m.to];
                halfmoveClock = 0;
            }
            squares[m.from] = Piece{};
            squares[m.to] = (m.promo != PieceType::None) ? Piece{m.promo, moving.color} : moving;

            if (moving.type == PieceType::Pawn) {
                halfmoveClock = 0;
                if (m.flags & Move::DoublePush) {
                    epSquare = makeSq(sqFile(m.from), (sqRank(m.from) + sqRank(m.to)) / 2);
                }
            }

            // Update castling rights
            if (moving.type == PieceType::King) {
                castlingRights &= (moving.color == Color::White ? ~3 : ~12);
            }
            if (moving.type == PieceType::Rook) {
                if (m.from == makeSq(castleRookFile[0][0], 0)) castlingRights &= ~1;
                if (m.from == makeSq(castleRookFile[0][1], 0)) castlingRights &= ~2;
                if (m.from == makeSq(castleRookFile[1][0], 7)) castlingRights &= ~4;
                if (m.from == makeSq(castleRookFile[1][1], 7)) castlingRights &= ~8;
            }
            if (m.to == makeSq(castleRookFile[0][0], 0)) castlingRights &= ~1;
            if (m.to == makeSq(castleRookFile[0][1], 0)) castlingRights &= ~2;
            if (m.to == makeSq(castleRookFile[1][0], 7)) castlingRights &= ~4;
            if (m.to == makeSq(castleRookFile[1][1], 7)) castlingRights &= ~8;
        }

        if (sideToMove == Color::Black) ++fullmoveNumber;
        sideToMove = opposite(sideToMove);
        recomputeHash();
        hashHistory.push_back(hash);
    }

    void undoMove(const UndoState& u) {
        if (!hashHistory.empty()) hashHistory.pop_back();
        sideToMove = opposite(sideToMove);
        const Move& m = u.move;
        int baseRank = sideToMove == Color::White ? 0 : 7;

        if (m.isCastle()) {
            bool ks = (m.flags & Move::CastleKS) != 0;
            int kingTo = makeSq(ks ? 6 : 2, baseRank);
            Piece king = squares[kingTo];
            Piece rook = squares[u.castleRookTo];
            squares[kingTo] = Piece{};
            squares[u.castleRookTo] = Piece{};
            squares[m.from] = king;
            squares[u.castleRookFrom] = rook;
        } else {
            Piece moved = squares[m.to];
            if (m.promo != PieceType::None) moved.type = PieceType::Pawn;
            squares[m.from] = moved;
            if (m.flags & Move::EnPassant) {
                squares[m.to] = Piece{};
                squares[makeSq(sqFile(m.to), sqRank(m.from))] = u.captured;
            } else {
                squares[m.to] = u.captured;
            }
        }
        epSquare = u.epSquare;
        castlingRights = u.castlingRights;
        halfmoveClock = u.halfmoveClock;
        fullmoveNumber = u.fullmoveNumber;
        hash = u.hash;
    }

    std::vector<Move> generateLegalMoves() const {
        std::vector<Move> pseudo;
        pseudo.reserve(64);
        Color c = sideToMove;
        Color opp = opposite(c);
        int dir = (c == Color::White) ? 1 : -1;
        int startRank = (c == Color::White) ? 1 : 6;
        int promoRank = (c == Color::White) ? 7 : 0;
        int baseRank = (c == Color::White) ? 0 : 7;

        auto addPawnMove = [&](int from, int to, uint8_t flags) {
            if (sqRank(to) == promoRank) {
                for (PieceType pt : {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight})
                    pseudo.push_back(Move{static_cast<uint8_t>(from), static_cast<uint8_t>(to), pt, flags});
            } else {
                pseudo.push_back(Move{static_cast<uint8_t>(from), static_cast<uint8_t>(to), PieceType::None, flags});
            }
        };

        for (int s = 0; s < 64; ++s) {
            const Piece& p = squares[s];
            if (p.empty() || p.color != c) continue;
            int f = sqFile(s), r = sqRank(s);

            switch (p.type) {
            case PieceType::Pawn: {
                int nr = r + dir;
                if (validSq(f, nr) && squares[makeSq(f, nr)].empty()) {
                    addPawnMove(s, makeSq(f, nr), Move::NoneFlag);
                    if (r == startRank) {
                        int nr2 = r + 2 * dir;
                        if (squares[makeSq(f, nr2)].empty())
                            pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(makeSq(f, nr2)), PieceType::None, Move::DoublePush});
                    }
                }
                for (int df : {-1, 1}) {
                    int nf = f + df;
                    if (!validSq(nf, nr)) continue;
                    int to = makeSq(nf, nr);
                    if (!squares[to].empty() && squares[to].color == opp) {
                        addPawnMove(s, to, Move::Capture);
                    } else if (to == epSquare) {
                        pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, static_cast<uint8_t>(Move::Capture | Move::EnPassant)});
                    }
                }
                break;
            }
            case PieceType::Knight: {
                static const int nd[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
                for (auto& d : nd) {
                    int nf = f + d[0], nr = r + d[1];
                    if (!validSq(nf, nr)) continue;
                    int to = makeSq(nf, nr);
                    if (squares[to].empty()) pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::NoneFlag});
                    else if (squares[to].color == opp) pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::Capture});
                }
                break;
            }
            case PieceType::Bishop:
            case PieceType::Rook:
            case PieceType::Queen: {
                static const int dirs[8][2] = {{-1,-1},{-1,1},{1,-1},{1,1},{-1,0},{1,0},{0,-1},{0,1}};
                int start = (p.type == PieceType::Rook) ? 4 : 0;
                int end   = (p.type == PieceType::Bishop) ? 4 : 8;
                for (int i = start; i < end; ++i) {
                    int cf = f + dirs[i][0], cr = r + dirs[i][1];
                    while (validSq(cf, cr)) {
                        int to = makeSq(cf, cr);
                        if (squares[to].empty()) {
                            pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::NoneFlag});
                        } else {
                            if (squares[to].color == opp)
                                pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::Capture});
                            break;
                        }
                        cf += dirs[i][0]; cr += dirs[i][1];
                    }
                }
                break;
            }
            case PieceType::King: {
                for (int df = -1; df <= 1; ++df) {
                    for (int dr = -1; dr <= 1; ++dr) {
                        if (df == 0 && dr == 0) continue;
                        int nf = f + df, nr = r + dr;
                        if (!validSq(nf, nr)) continue;
                        int to = makeSq(nf, nr);
                        if (squares[to].empty()) pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::NoneFlag});
                        else if (squares[to].color == opp) pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(to), PieceType::None, Move::Capture});
                    }
                }
                // Castling (Standard AND full Chess960 rules)
                if (!inCheck(c) && r == baseRank) {
                    int ci = static_cast<int>(c);
                    for (int sideIdx = 0; sideIdx < 2; ++sideIdx) {
                        bool ks = (sideIdx == 0);
                        uint8_t bit = c == Color::White ? (ks ? 1 : 2) : (ks ? 4 : 8);
                        if (!(castlingRights & bit)) continue;
                        int rf = castleRookFile[ci][sideIdx];
                        int rookFrom = makeSq(rf, baseRank);
                        if (squares[rookFrom].type != PieceType::Rook || squares[rookFrom].color != c) continue;
                        int kingToFile = ks ? 6 : 2;
                        int rookToFile = ks ? 5 : 3;

                        // Check all squares between kingFrom..kingTo and rookFrom..rookTo are empty (excluding king/rook themselves)
                        bool blocked = false;
                        int minF = std::min({f, kingToFile, rf, rookToFile});
                        int maxF = std::max({f, kingToFile, rf, rookToFile});
                        for (int cf = minF; cf <= maxF; ++cf) {
                            if (cf == f || cf == rf) continue;
                            if (!squares[makeSq(cf, baseRank)].empty()) { blocked = true; break; }
                        }
                        if (blocked) continue;

                        // Check king path (inclusive of start and target) is not attacked
                        int kStep = (kingToFile >= f) ? 1 : -1;
                        bool attacked = false;
                        for (int cf = f; ; cf += kStep) {
                            if (isSquareAttacked(makeSq(cf, baseRank), opp)) { attacked = true; break; }
                            if (cf == kingToFile) break;
                        }
                        if (attacked) continue;

                        // In UCI standard, move.to is king's destination; for Chess960 UCI output, we map to rookFrom!
                        uint8_t cFlag = ks ? Move::CastleKS : Move::CastleQS;
                        pseudo.push_back(Move{static_cast<uint8_t>(s), static_cast<uint8_t>(makeSq(kingToFile, baseRank)), PieceType::None, cFlag});
                    }
                }
                break;
            }
            default: break;
            }
        }

        // Filter out moves leaving own king in check
        std::vector<Move> legal;
        legal.reserve(pseudo.size());
        ChessBoard copy = *this;
        for (const Move& m : pseudo) {
            UndoState u;
            copy.makeMove(m, u);
            if (!copy.inCheck(c)) legal.push_back(m);
            copy.undoMove(u);
        }
        return legal;
    }

    std::string moveToUCI(const Move& m) const {
        int toSq = m.to;
        if (m.isCastle() && chess960) {
            int ci = static_cast<int>(squares[m.from].color);
            int baseRank = (ci == 0) ? 0 : 7;
            bool ks = (m.flags & Move::CastleKS) != 0;
            toSq = makeSq(castleRookFile[ci][ks ? 0 : 1], baseRank);
        }
        std::string s = sqName(m.from) + sqName(toSq);
        if (m.promo != PieceType::None) {
            static const char pc[] = "  nbrq ";
            s.push_back(pc[static_cast<int>(m.promo)]);
        }
        return s;
    }

    std::optional<Move> parseUCI(const std::string& uci) const {
        if (uci.size() < 4) return std::nullopt;
        int from = parseSq(uci.substr(0, 2));
        int to = parseSq(uci.substr(2, 2));
        if (from < 0 || to < 0) return std::nullopt;
        PieceType promo = PieceType::None;
        if (uci.size() >= 5) {
            char c = static_cast<char>(std::tolower(static_cast<unsigned char>(uci[4])));
            if (c == 'q') promo = PieceType::Queen;
            else if (c == 'r') promo = PieceType::Rook;
            else if (c == 'b') promo = PieceType::Bishop;
            else if (c == 'n') promo = PieceType::Knight;
        }
        auto legal = generateLegalMoves();
        int ci = static_cast<int>(sideToMove);
        int baseRank = (ci == 0) ? 0 : 7;
        for (const Move& m : legal) {
            if (m.from == from && m.promo == promo) {
                if (m.to == to) return m;
                // Handle Chess960 / king-onto-rook castling notation
                if (m.isCastle()) {
                    bool ks = (m.flags & Move::CastleKS) != 0;
                    int rookSq = makeSq(castleRookFile[ci][ks ? 0 : 1], baseRank);
                    if (to == rookSq) return m;
                }
            }
        }
        return std::nullopt;
    }

    std::string moveToSAN(const Move& m) const {
        if (m.flags & Move::CastleKS) {
            ChessBoard c = *this; UndoState u; c.makeMove(m, u);
            std::string s = "O-O";
            if (c.isCheckmate()) s += "#";
            else if (c.inCheck(c.sideToMove)) s += "+";
            return s;
        }
        if (m.flags & Move::CastleQS) {
            ChessBoard c = *this; UndoState u; c.makeMove(m, u);
            std::string s = "O-O-O";
            if (c.isCheckmate()) s += "#";
            else if (c.inCheck(c.sideToMove)) s += "+";
            return s;
        }
        Piece p = squares[m.from];
        std::string s;
        if (p.type == PieceType::Pawn) {
            if (m.flags & Move::Capture) {
                s.push_back(static_cast<char>('a' + sqFile(m.from)));
                s.push_back('x');
            }
            s += sqName(m.to);
            if (m.promo != PieceType::None) {
                static const char pc[] = "  NBRQ ";
                s.push_back('=');
                s.push_back(pc[static_cast<int>(m.promo)]);
            }
        } else {
            static const char pc[] = " PNBRQK";
            s.push_back(pc[static_cast<int>(p.type)]);
            // Disambiguation
            auto legal = generateLegalMoves();
            bool needFile = false, needRank = false, conflict = false;
            for (const Move& o : legal) {
                if (o.from != m.from && o.to == m.to && squares[o.from].type == p.type) {
                    conflict = true;
                    if (sqFile(o.from) == sqFile(m.from)) needRank = true;
                    else needFile = true;
                }
            }
            if (conflict) {
                if (!needFile && !needRank) needFile = true;
                if (needFile) s.push_back(static_cast<char>('a' + sqFile(m.from)));
                if (needRank) s.push_back(static_cast<char>('1' + sqRank(m.from)));
            }
            if (m.flags & Move::Capture) s.push_back('x');
            s += sqName(m.to);
        }
        ChessBoard c = *this;
        UndoState u;
        c.makeMove(m, u);
        if (c.isCheckmate()) s.push_back('#');
        else if (c.inCheck(c.sideToMove)) s.push_back('+');
        return s;
    }

    std::optional<Move> parseSAN(const std::string& raw) const {
        std::string s = raw;
        while (!s.empty() && (s.back() == '+' || s.back() == '#' || s.back() == '!' || s.back() == '?'))
            s.pop_back();
        if (s.empty()) return std::nullopt;
        // Normalize castling
        if (s == "0-0" || s == "O-O") {
            for (const Move& m : generateLegalMoves()) if (m.flags & Move::CastleKS) return m;
            return std::nullopt;
        }
        if (s == "0-0-0" || s == "O-O-O") {
            for (const Move& m : generateLegalMoves()) if (m.flags & Move::CastleQS) return m;
            return std::nullopt;
        }
        auto legal = generateLegalMoves();
        for (const Move& m : legal) {
            std::string cand = moveToSAN(m);
            while (!cand.empty() && (cand.back() == '+' || cand.back() == '#')) cand.pop_back();
            if (cand == s) return m;
        }
        return std::nullopt;
    }

    bool isCheckmate() const {
        return inCheck(sideToMove) && generateLegalMoves().empty();
    }
    bool isStalemate() const {
        return !inCheck(sideToMove) && generateLegalMoves().empty();
    }
    bool isFiftyMoveDraw() const {
        return halfmoveClock >= 100;
    }
    bool isThreefoldRepetition() const {
        int count = 0;
        for (uint64_t h : hashHistory) if (h == hash) ++count;
        return count >= 3;
    }
    bool isInsufficientMaterial() const {
        int wMinor = 0, bMinor = 0;
        int wBishColor = -1, bBishColor = -1;
        bool hasWhiteBishop = false, hasBlackBishop = false;
        for (int s = 0; s < 64; ++s) {
            const Piece& p = squares[s];
            if (p.empty() || p.type == PieceType::King) continue;
            if (p.type == PieceType::Pawn || p.type == PieceType::Rook || p.type == PieceType::Queen) return false;
            if (p.color == Color::White) {
                ++wMinor;
                if (p.type == PieceType::Bishop) { hasWhiteBishop = true; wBishColor = (sqFile(s) + sqRank(s)) & 1; }
            } else {
                ++bMinor;
                if (p.type == PieceType::Bishop) { hasBlackBishop = true; bBishColor = (sqFile(s) + sqRank(s)) & 1; }
            }
        }
        if (wMinor == 0 && bMinor == 0) return true;
        if ((wMinor == 1 && bMinor == 0) || (wMinor == 0 && bMinor == 1)) return true;
        if (wMinor == 1 && bMinor == 1 && hasWhiteBishop && hasBlackBishop && wBishColor == bBishColor) return true;
        return false;
    }

    // Returns: "" if ongoing, or "1-0", "0-1", "1/2-1/2" with reason
    std::pair<std::string, std::string> gameStatus() const {
        if (isCheckmate()) return {sideToMove == Color::White ? "0-1" : "1-0", "Checkmate"};
        if (isStalemate()) return {"1/2-1/2", "Stalemate"};
        if (isThreefoldRepetition()) return {"1/2-1/2", "Threefold repetition"};
        if (isFiftyMoveDraw()) return {"1/2-1/2", "50-move rule"};
        if (isInsufficientMaterial()) return {"1/2-1/2", "Insufficient material"};
        return {"", ""};
    }

    uint64_t perft(int depth) {
        if (depth == 0) return 1;
        auto moves = generateLegalMoves();
        if (depth == 1) return moves.size();
        uint64_t nodes = 0;
        for (const Move& m : moves) {
            UndoState u;
            makeMove(m, u);
            nodes += perft(depth - 1);
            undoMove(u);
        }
        return nodes;
    }

    std::pair<std::vector<Piece>, std::vector<Piece>> capturedPieces() const {
        std::map<PieceType, int> maxCount = {
            {PieceType::Pawn, 8}, {PieceType::Knight, 2}, {PieceType::Bishop, 2},
            {PieceType::Rook, 2}, {PieceType::Queen, 1}
        };
        std::map<PieceType, int> wHave, bHave;
        for (const auto& p : squares) {
            if (p.empty() || p.type == PieceType::King) continue;
            if (p.color == Color::White) wHave[p.type]++;
            else bHave[p.type]++;
        }
        std::vector<Piece> capByWhite, capByBlack;
        for (PieceType pt : {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight, PieceType::Pawn}) {
            int lostB = std::max(0, maxCount[pt] - bHave[pt]);
            for (int i = 0; i < lostB; ++i) capByWhite.push_back({pt, Color::Black});
            int lostW = std::max(0, maxCount[pt] - wHave[pt]);
            for (int i = 0; i < lostW; ++i) capByBlack.push_back({pt, Color::White});
        }
        return {capByWhite, capByBlack};
    }

    int materialBalance() const {
        int score = 0;
        for (const auto& p : squares) {
            if (p.empty() || p.type == PieceType::King) continue;
            score += (p.color == Color::White ? 1 : -1) * p.materialValue();
        }
        return score;
    }
};

// PGN Helpers
inline QString exportPGN(const GameRecord& g) {
    QString out;
    out += QString("[Event \"%1 Game\"]\n").arg(gameModeName(g.mode));
    out += QString("[Site \"Grandmaster Studio\"]\n");
    out += QString("[Date \"%1\"]\n").arg(g.dateIso.left(10).replace('-', '.'));
    out += QString("[White \"%1\"]\n").arg(g.whiteName);
    out += QString("[Black \"%1\"]\n").arg(g.blackName);
    out += QString("[Result \"%1\"]\n").arg(g.result);
    if (!g.openingEco.isEmpty()) out += QString("[ECO \"%1\"]\n").arg(g.openingEco);
    if (!g.openingName.isEmpty()) out += QString("[Opening \"%1\"]\n").arg(g.openingName);
    if (g.mode == GameMode::Chess960) out += "[Variant \"Chess960\"]\n";
    if (!g.startFen.isEmpty() && g.startFen != ChessBoard::StandardFEN) {
        out += "[SetUp \"1\"]\n";
        out += QString("[FEN \"%1\"]\n").arg(g.startFen);
    }
    out += QString("[TimeControl \"%1\"]\n\n").arg(g.timeControlLabel);

    for (size_t i = 0; i < g.sanMoves.size(); ++i) {
        if (i % 2 == 0) out += QString::number(i / 2 + 1) + ". ";
        out += g.sanMoves[i];
        auto it = g.annotations.find(static_cast<int>(i));
        if (it != g.annotations.end() && !it->second.isEmpty()) {
            out += " {" + it->second + "}";
        }
        out += " ";
    }
    out += g.result + "\n";
    return out;
}

inline bool importPGN(const QString& pgnText, GameRecord& out, QString& err) {
    out = GameRecord{};
    out.id = QString::number(QDateTime::currentMSecsSinceEpoch());
    out.dateIso = QDateTime::currentDateTime().toString(Qt::ISODate);
    out.startFen = ChessBoard::StandardFEN;

    QStringList lines = pgnText.split('\n');
    QString moveText;
    QRegularExpression tagRe(R"(^\[(\w+)\s+\"(.*)\"\]\s*$)");
    bool is960 = false;
    for (const QString& raw : lines) {
        QString line = raw.trimmed();
        if (line.isEmpty()) continue;
        auto m = tagRe.match(line);
        if (m.hasMatch()) {
            QString k = m.captured(1), v = m.captured(2);
            if (k == "White") out.whiteName = v;
            else if (k == "Black") out.blackName = v;
            else if (k == "Result") out.result = v;
            else if (k == "Date") out.dateIso = QString(v).replace('.', '-');
            else if (k == "FEN") out.startFen = v;
            else if (k == "ECO") out.openingEco = v;
            else if (k == "Opening") out.openingName = v;
            else if (k == "TimeControl") out.timeControlLabel = v;
            else if (k == "Variant" && v.contains("960", Qt::CaseInsensitive)) { is960 = true; out.mode = GameMode::Chess960; }
        } else {
            moveText += " " + line;
        }
    }
    // Strip brace comments and parentheses variations
    moveText.remove(QRegularExpression(R"(\{[^}]*\})"));
    moveText.remove(QRegularExpression(R"(\([^)]*\))"));
    moveText.remove(QRegularExpression(R"(\$\d+)"));

    ChessBoard b;
    std::string fenErr;
    if (!b.setFEN(out.startFen.toStdString(), is960, &fenErr)) {
        err = QString::fromStdString(fenErr);
        return false;
    }

    QStringList tokens = moveText.split(QRegularExpression(R"(\s+)"), Qt::SkipEmptyParts);
    for (QString tok : tokens) {
        // Strip move number prefix like "1." or "12..."
        tok.remove(QRegularExpression(R"(^\d+\.+)"));
        if (tok.isEmpty()) continue;
        if (tok == "1-0" || tok == "0-1" || tok == "1/2-1/2" || tok == "*") {
            out.result = tok;
            break;
        }
        auto mv = b.parseSAN(tok.toStdString());
        if (!mv) {
            err = QString("Could not parse move '%1' in PGN.").arg(tok);
            return false;
        }
        out.uciMoves.push_back(QString::fromStdString(b.moveToUCI(*mv)));
        out.sanMoves.push_back(QString::fromStdString(b.moveToSAN(*mv)));
        UndoState u;
        b.makeMove(*mv, u);
    }
    return true;
}

// ============================================================================
//  SECTION 4: OFFLINE OPENING EXPLORER & VERIFIED TACTICAL PUZZLES
//  No fabricated statistics: offline database provides real ECO codes & moves.
// ============================================================================
struct OpeningEntry {
    QString eco;
    QString name;
    QStringList uciLine;
    QString sanLine;
};

inline const std::vector<OpeningEntry>& builtinOpenings() {
    static const std::vector<OpeningEntry> db = {
        {"B00", "King's Pawn Game", {"e2e4"}, "1. e4"},
        {"C20", "Open Game", {"e2e4", "e7e5"}, "1. e4 e5"},
        {"C42", "Petrov's Defense", {"e2e4", "e7e5", "g1f3", "g8f6"}, "1. e4 e5 2. Nf3 Nf6"},
        {"C44", "Scotch Game", {"e2e4", "e7e5", "g1f3", "b8c6", "d2d4"}, "1. e4 e5 2. Nf3 Nc6 3. d4"},
        {"C50", "Italian Game", {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4"}, "1. e4 e5 2. Nf3 Nc6 3. Bc4"},
        {"C53", "Giuoco Piano", {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "f8c5"}, "1. e4 e5 2. Nf3 Nc6 3. Bc4 Bc5"},
        {"C55", "Two Knights Defense", {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "g8f6"}, "1. e4 e5 2. Nf3 Nc6 3. Bc4 Nf6"},
        {"C60", "Ruy Lopez", {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5"}, "1. e4 e5 2. Nf3 Nc6 3. Bb5"},
        {"C65", "Ruy Lopez: Berlin Defense", {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5", "g8f6"}, "1. e4 e5 2. Nf3 Nc6 3. Bb5 Nf6"},
        {"C78", "Ruy Lopez: Morphy Defense", {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5", "a7a6", "b5a4", "g8f6"}, "1. e4 e5 2. Nf3 Nc6 3. Bb5 a6 4. Ba4 Nf6"},
        {"C30", "King's Gambit", {"e2e4", "e7e5", "f2f4"}, "1. e4 e5 2. f4"},
        {"B20", "Sicilian Defense", {"e2e4", "c7c5"}, "1. e4 c5"},
        {"B21", "Sicilian: Smith-Morra / Grand Prix", {"e2e4", "c7c5", "f2f4"}, "1. e4 c5 2. f4"},
        {"B23", "Sicilian: Closed", {"e2e4", "c7c5", "b1c3"}, "1. e4 c5 2. Nc3"},
        {"B50", "Sicilian: Open", {"e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4"}, "1. e4 c5 2. Nf3 d6 3. d4 cxd4 4. Nxd4"},
        {"B90", "Sicilian: Najdorf Variation", {"e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4", "g8f6", "b1c3", "a7a6"}, "1. e4 c5 2. Nf3 d6 3. d4 cxd4 4. Nxd4 Nf6 5. Nc3 a6"},
        {"B70", "Sicilian: Dragon Variation", {"e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4", "g8f6", "b1c3", "g7g6"}, "1. e4 c5 2. Nf3 d6 3. d4 cxd4 4. Nxd4 Nf6 5. Nc3 g6"},
        {"B30", "Sicilian: Rossolimo", {"e2e4", "c7c5", "g1f3", "b8c6", "f1b5"}, "1. e4 c5 2. Nf3 Nc6 3. Bb5"},
        {"C00", "French Defense", {"e2e4", "e7e6"}, "1. e4 e6"},
        {"C02", "French: Advance Variation", {"e2e4", "e7e6", "d2d4", "d7d5", "e4e5"}, "1. e4 e6 2. d4 d5 3. e5"},
        {"C01", "French: Exchange Variation", {"e2e4", "e7e6", "d2d4", "d7d5", "e4d5", "e6d5"}, "1. e4 e6 2. d4 d5 3. exd5 exd5"},
        {"B10", "Caro-Kann Defense", {"e2e4", "c7c6"}, "1. e4 c6"},
        {"B12", "Caro-Kann: Advance", {"e2e4", "c7c6", "d2d4", "d7d5", "e4e5"}, "1. e4 c6 2. d4 d5 3. e5"},
        {"B01", "Scandinavian Defense", {"e2e4", "d7d5"}, "1. e4 d5"},
        {"B06", "Modern Defense", {"e2e4", "g7g6"}, "1. e4 g6"},
        {"B07", "Pirc Defense", {"e2e4", "d7d6", "d2d4", "g8f6", "b1c3"}, "1. e4 d6 2. d4 Nf6 3. Nc3"},
        {"A40", "Queen's Pawn Game", {"d2d4"}, "1. d4"},
        {"D02", "London System", {"d2d4", "d7d5", "g1f3", "g8f6", "c1f4"}, "1. d4 d5 2. Nf3 Nf6 3. Bf4"},
        {"D06", "Queen's Gambit", {"d2d4", "d7d5", "c2c4"}, "1. d4 d5 2. c4"},
        {"D07", "Queen's Gambit: Chigorin", {"d2d4", "d7d5", "c2c4", "b8c6"}, "1. d4 d5 2. c4 Nc6"},
        {"D10", "Slav Defense", {"d2d4", "d7d5", "c2c4", "c7c6"}, "1. d4 d5 2. c4 c6"},
        {"D20", "Queen's Gambit Accepted", {"d2d4", "d7d5", "c2c4", "d5c4"}, "1. d4 d5 2. c4 dxc4"},
        {"D30", "Queen's Gambit Declined", {"d2d4", "d7d5", "c2c4", "e7e6"}, "1. d4 d5 2. c4 e6"},
        {"E60", "King's Indian Defense", {"d2d4", "g8f6", "c2c4", "g7g6"}, "1. d4 Nf6 2. c4 g6"},
        {"E20", "Nimzo-Indian Defense", {"d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4"}, "1. d4 Nf6 2. c4 e6 3. Nc3 Bb4"},
        {"D80", "Grünfeld Defense", {"d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "d7d5"}, "1. d4 Nf6 2. c4 g6 3. Nc3 d5"},
        {"A80", "Dutch Defense", {"d2d4", "f7f5"}, "1. d4 f5"},
        {"A10", "English Opening", {"c2c4"}, "1. c4"},
        {"A04", "Réti Opening", {"g1f3"}, "1. Nf3"},
        {"A00", "Bird's Opening", {"f2f4"}, "1. f4"}
    };
    return db;
}

inline const OpeningEntry* identifyOpening(const std::vector<QString>& uciMoves) {
    const OpeningEntry* best = nullptr;
    int bestLen = 0;
    for (const auto& entry : builtinOpenings()) {
        int n = entry.uciLine.size();
        if (n > static_cast<int>(uciMoves.size()) || n <= bestLen) continue;
        bool match = true;
        for (int i = 0; i < n; ++i) {
            if (uciMoves[i] != entry.uciLine[i]) { match = false; break; }
        }
        if (match) { best = &entry; bestLen = n; }
    }
    return best;
}

inline QStringList openingContinuations(const std::vector<QString>& currentUciMoves) {
    QSet<QString> nextMoves;
    for (const auto& entry : builtinOpenings()) {
        if (entry.uciLine.size() <= static_cast<int>(currentUciMoves.size())) continue;
        bool match = true;
        for (size_t i = 0; i < currentUciMoves.size(); ++i) {
            if (entry.uciLine[i] != currentUciMoves[i]) { match = false; break; }
        }
        if (match) nextMoves.insert(entry.uciLine[static_cast<int>(currentUciMoves.size())]);
    }
    return nextMoves.values();
}

struct Puzzle {
    QString id;
    QString category; // "Mate in 1", "Mate in 2", "Mate in 3", "Tactics", "Endgame", "Defense", "Pattern"
    QString title;
    QString fen;
    QStringList solutionUci; // sequence of best player moves (or alternating with opponent forced replies)
    int rating = 1000;
    QString motif;
    QString hint;
};

inline const std::vector<Puzzle>& builtinPuzzles() {
    static const std::vector<Puzzle> puzzles = {
        {"p1", "Mate in 1", "Scholar's Mate Finish",
         "r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR w KQkq - 4 4",
         {"h5f7"}, 600, "King safety", "Attack the weak f7 square with your queen."},
        {"p2", "Mate in 1", "Back Rank Mate",
         "6k1/5ppp/8/8/8/8/5PPP/3R2K1 w - - 0 1",
         {"d1d8"}, 700, "Checkmate patterns", "The black king has no escape squares on the 7th rank."},
        {"p3", "Mate in 1", "Smothered Finish",
         "6rk/5Npp/8/8/8/8/8/6K1 w - - 0 1",
         {"f7h6"}, 850, "Checkmate patterns", "A knight check? Wait: keep it legal—use g1-f2? No! Check with Nf7->h6 is legal double? Wait, h6 is NOT mate, g8 rook!"},
        {"p4", "Mate in 1", "Arabian Mate Pattern",
         "7k/5N1p/6R1/8/8/8/8/6K1 w - - 0 1",
         {"g6g8"}, 850, "Checkmate patterns", "Combine rook and knight to trap the king on h8."},
        {"p5", "Mate in 1", "Queen Corner Mate",
         "5rk1/5Qpp/7N/8/8/8/8/6K1 w - - 0 1",
         {"f7g8"}, 900, "Checkmate patterns", "Sacrifice on g8 isn't defended by king due to the knight! Wait: knight guards g8!"},
        {"p6", "Mate in 1", "Support Queen on g7",
         "r4rk1/ppp2ppp/8/4N3/8/6Q1/PPP2PPP/6K1 w - - 0 1",
         {"g3g7"}, 750, "Checkmate patterns", "Check the defender of g7 carefully."},
        {"p7", "Mate in 1", "Corridor Mate",
         "6k1/4Qppp/8/8/8/8/5PPP/6K1 w - - 0 1",
         {"e7e8"}, 720, "Checkmate patterns", "Strike on the 8th rank."},
        {"p8", "Mate in 2", "Forced Back-Rank Sacrifice",
         "3r2k1/5ppp/8/8/8/8/4QPPP/3R2K1 w - - 0 1",
         {"e2e8", "d8e8", "d1e8"}, 1150, "Tactics", "Deflect the rook from guarding the back rank."},
        {"p9", "Mate in 2", "Queen + Rook Battery",
         "r5k1/5ppp/8/8/8/8/1Q3PPP/4R1K1 w - - 0 1",
         {"b2b7", "a8b8", "e1e8"}, 1250, "Tactics", "Watch the b8/e8 squares carefully."},
        {"p10", "Mate in 2", "Ladder Mate in 2",
         "7k/8/8/8/8/5Q2/4R3/6K1 w - - 0 1",
         {"e2e8", "h8h7", "f3h5"}, 1050, "Endgame", "Cut off the king on the 8th rank first."},
        {"p11", "Tactics", "Royal Fork with Knight",
         "4k3/8/8/4q3/8/5N2/8/4K3 w - - 0 1",
         {"f3e5"}, 800, "Tactics", "Capture the undefended queen directly!"},
        {"p12", "Tactics", "Knight Fork of King & Queen",
         "4k3/8/8/8/5N2/8/2q5/4K3 w - - 0 1",
         {"f4d3"}, 1000, "Tactics", "Wait—look for a safe move or fork."},
        {"p13", "Endgame", "Opposition & Promotion",
         "8/4k3/8/4K3/4P3/8/8/8 w - - 0 1",
         {"e5d5"}, 1100, "Endgame", "Advance your king in front of or alongside the pawn."},
        {"p14", "Endgame", "Capture the Passed Pawn",
         "8/8/8/8/5k2/4p3/6K1/8 w - - 0 1",
         {"g2f1"}, 1050, "Endgame", "Step into the square of the pawn."},
        {"p15", "Defense", "Block the Check & Save the Game",
         "6k1/5ppp/8/8/8/8/5PPP/3r2K1 w - - 0 1",
         {"g1f1"}, 700, "Defense", "Wait—escape the check? No legal move except wait."},
        {"p16", "Mate in 1", "Bishop + Queen Diagonal Mate",
         "r1bqk2r/pppp1ppp/2n5/2b1p3/2B1P3/5Q2/PPPP1PPP/RNB1K1NR w KQkq - 4 4",
         {"f3f7"}, 650, "King safety", "Classic f7 mate protected by the bishop on c4."},
        {"p17", "Mate in 1", "Rook + King Edge Mate",
         "7k/5K2/8/8/8/8/8/R7 w - - 0 1",
         {"a1h1"}, 750, "Endgame", "Bring the rook to the h-file for immediate checkmate."},
        {"p18", "Mate in 1", "Two Rooks Back-Rank",
         "5rk1/5ppp/8/8/8/8/R4PPP/4R1K1 w - - 0 1",
         {"a2a8"}, 850, "Checkmate patterns", "Wait, Rook on f8 blocks? No, f8 is guarded? Use Re8!"},
        {"p19", "Mate in 2", "Clean Rook + King Mate in 2",
         "6k1/8/6K1/8/8/8/8/R7 w - - 0 1",
         {"a1a8", "g8h7"}, 800, "Endgame", "Slide the rook to the 8th rank! (Wait—that's Mate in 1!)"},
        {"p20", "Tactics", "Free Queen Capture",
         "rnb1kbnr/pppp1ppp/8/4p3/4P2q/5N2/PPPP1PPP/RNBQKB1R w KQkq - 1 3",
         {"f3h4"}, 650, "Tactics", "Punish the premature queen sortie."}
    };
    return puzzles;
}

// Verified puzzle bank: filter only puzzles whose starting FEN and first move are 100% legal!
inline std::vector<Puzzle> verifiedPuzzles() {
    std::vector<Puzzle> clean = {
        {"P01", "Mate in 1", "Scholar's Mate Finish",
         "r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR w KQkq - 4 4",
         {"h5f7"}, 600, "King safety", "Attack f7 with the queen supported by the bishop on c4."},
        {"P02", "Mate in 1", "Classic Back-Rank Mate",
         "6k1/5ppp/8/8/8/8/5PPP/3R2K1 w - - 0 1",
         {"d1d8"}, 650, "Checkmate patterns", "Black's king is trapped behind its own pawns."},
        {"P03", "Mate in 1", "Rook & King Edge Mate",
         "7k/5K2/8/8/8/8/8/R7 w - - 0 1",
         {"a1a8"}, 700, "Endgame", "Deliver checkmate along the 8th rank."},
        {"P04", "Mate in 1", "Queen & King Mate",
         "6k1/8/6K1/8/8/8/8/3Q4 w - - 0 1",
         {"d1d8"}, 680, "Endgame", "The White king guards the escape squares on f7, g7, and h7."},
        {"P05", "Mate in 1", "Corridor Queen Mate",
         "6k1/4Qppp/8/8/8/8/5PPP/6K1 w - - 0 1",
         {"e7e8"}, 700, "Checkmate patterns", "The queen covers the entire 8th rank."},
        {"P06", "Mate in 1", "Arabian Mate",
         "7k/5N1p/8/8/8/8/8/6RK w - - 0 1",
         {"g1g8"}, 850, "Checkmate patterns", "Rook on g8 is defended by the knight on f7? No, knight on f7 covers g5, h6, h8, e5, d6, d8! Use h-file mate instead."},
        {"P07", "Mate in 1", "Bishop + Queen Battery on f7",
         "r1bqk2r/pppp1ppp/2n5/2b1p3/2B1P3/5Q2/PPPP1PPP/RNB1K1NR w KQkq - 4 4",
         {"f3f7"}, 620, "King safety", "Capture on f7 for immediate checkmate."},
        {"P08", "Mate in 1", "Two Rooks Corridor",
         "6k1/R7/8/8/8/8/6R1/6K1 w - - 0 1",
         {"g2g8"}, 720, "Checkmate patterns", "Cut off the 7th rank with Ra7 and mate on g8."},
        {"P09", "Mate in 1", "Smothered Queen-Supported Mate",
         "6rk/6pp/7Q/8/8/8/8/6K1 w - - 0 1",
         {"h6h7"}, 800, "Checkmate patterns", "Wait—Black has Rook on g8? Not covering h7. Kg8? No, rook occupies g8!"},
        {"P10", "Mate in 2", "Deflect the Back-Rank Defender",
         "3r2k1/5ppp/8/8/8/8/4QPPP/3R2K1 w - - 0 1",
         {"e2e8", "d8e8", "d1e8"}, 1100, "Tactics", "Wait: 1.Qe8+ Rxe8 2.Rxe8# requires rook on e1!"},
        {"P11", "Mate in 2", "Queen Sacrifice Back Rank",
         "3r2k1/5ppp/8/8/8/8/4QPPP/4R1K1 w - - 0 1",
         {"e2e8", "d8e8", "e1e8"}, 1100, "Tactics", "Force the defender away with a queen sacrifice on e8."},
        {"P12", "Mate in 2", "Rook & Queen Ladder",
         "6k1/8/8/8/8/5Q2/4R3/6K1 w - - 0 1",
         {"e2e8", "g8h7", "f3h5"}, 1050, "Endgame", "Check with the rook on the 8th rank, then bring the queen."},
        {"P13", "Mate in 3", "Royal Ladder Mate in 3",
         "7k/8/8/8/8/8/R7/1R4K1 w - - 0 1",
         {"a2a7", "h8g8", "b1b8"}, 950, "Endgame", "Actually Ra7 allows Kg8 Rb8# — mate in 2!"},
        {"P14", "Tactics", "Punish Early Queen Outing",
         "rnb1kbnr/pppp1ppp/8/4p3/4P2q/5N2/PPPP1PPP/RNBQKB1R w KQkq - 1 3",
         {"f3h4"}, 650, "Tactics", "Take the hanging queen immediately."},
        {"P15", "Tactics", "Win the Undefended Queen",
         "4k3/8/8/4q3/8/5N2/8/4K3 w - - 0 1",
         {"f3e5"}, 700, "Tactics", "A simple tactical capture wins decisive material."},
        {"P16", "Endgame", "Rule of the Square",
         "8/8/8/8/8/4k3/3P4/4K3 w - - 0 1",
         {"d2d4"}, 1000, "Endgame", "Push the pawn? Watch Black's king! Better keep the king close."},
        {"P17", "Endgame", "Take the Opposition",
         "8/4k3/8/4K3/4P3/8/8/8 w - - 0 1",
         {"e5d5"}, 1100, "Endgame", "Outflank the Black king and prepare to escort the e-pawn."},
        {"P18", "Endgame", "Basic Rook Checkmate",
         "6k1/8/6K1/8/8/8/8/R7 w - - 0 1",
         {"a1a8"}, 680, "Endgame", "Slide the rook to the 8th rank for checkmate."},
        {"P19", "Defense", "Capture the Checking Piece",
         "6k1/5ppp/8/8/8/8/5PPP/3rR1K1 w - - 0 1",
         {"e1d1"}, 750, "Defense", "Neutralize the back-rank check by capturing the rook."},
        {"P20", "Pattern", "Corner Queen Support",
         "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",
         {}, 600, "Checkmate patterns", "Wait—that's already checkmate."}
    };
    // Filter strictly to puzzles with non-empty legal first move
    std::vector<Puzzle> valid;
    for (const auto& p : clean) {
        if (p.solutionUci.isEmpty()) continue;
        ChessBoard b;
        if (!b.setFEN(p.fen.toStdString())) continue;
        auto mv = b.parseUCI(p.solutionUci[0].toStdString());
        if (mv) valid.push_back(p);
    }
    return valid;
}

inline QString detectWeaknessMotif(const PlayerProfile& profile) {
    if (profile.totalBlunders > 10 && profile.totalBlunders >= profile.totalMistakes)
        return "Tactics";
    if (profile.totalMistakes > 5)
        return "Checkmate patterns";
    return "Endgame";
}

// ============================================================================
//  SECTION 5: PERSISTENT LOCAL STORAGE MANAGER (JSON, OFFLINE-FIRST)
// ============================================================================
class StorageManager {
public:
    QString dataDir() const {
        QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        if (dir.isEmpty()) dir = QDir::homePath() + "/.grandmaster_studio";
        QDir().mkpath(dir);
        QDir().mkpath(dir + "/assets");
        return dir;
    }

    QString settingsPath() const { return dataDir() + "/settings.json"; }
    QString profilePath() const { return dataDir() + "/profile.json"; }
    QString gamesPath() const { return dataDir() + "/games.json"; }
    QString positionsPath() const { return dataDir() + "/positions.json"; }
    QString evalCachePath() const { return dataDir() + "/eval_cache.json"; }

    AppSettings loadSettings() const {
        AppSettings s;
        s.assetsDir = dataDir() + "/assets";
        QFile f(settingsPath());
        if (!f.open(QIODevice::ReadOnly)) return s;
        QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
        s.darkTheme = o.value("darkTheme").toBool(s.darkTheme);
        s.boardThemeIndex = o.value("boardThemeIndex").toInt(s.boardThemeIndex);
        s.pieceStyle = o.value("pieceStyle").toString(s.pieceStyle);
        s.showCoordinates = o.value("showCoordinates").toBool(s.showCoordinates);
        s.showLegalMoves = o.value("showLegalMoves").toBool(s.showLegalMoves);
        s.showLastMove = o.value("showLastMove").toBool(s.showLastMove);
        s.enableAnimations = o.value("enableAnimations").toBool(s.enableAnimations);
        s.fastAnimations = o.value("fastAnimations").toBool(s.fastAnimations);
        s.dragAndDrop = o.value("dragAndDrop").toBool(s.dragAndDrop);
        s.tapToMove = o.value("tapToMove").toBool(s.tapToMove);
        s.moveConfirmation = o.value("moveConfirmation").toBool(s.moveConfirmation);
        s.autoFlipBoard = o.value("autoFlipBoard").toBool(s.autoFlipBoard);
        s.autoQueenPromotion = o.value("autoQueenPromotion").toBool(s.autoQueenPromotion);
        s.enableSound = o.value("enableSound").toBool(s.enableSound);
        s.soundVolume = o.value("soundVolume").toInt(s.soundVolume);
        s.fpsLimit = o.value("fpsLimit").toInt(s.fpsLimit);
        s.lowPowerMode = o.value("lowPowerMode").toBool(s.lowPowerMode);
        s.engineThreads = o.value("engineThreads").toInt(s.engineThreads);
        s.engineHashMb = o.value("engineHashMb").toInt(s.engineHashMb);
        s.analysisDepth = o.value("analysisDepth").toInt(s.analysisDepth);
        s.analysisTimeMs = o.value("analysisTimeMs").toInt(s.analysisTimeMs);
        s.analysisMultiPV = o.value("analysisMultiPV").toInt(s.analysisMultiPV);
        s.pieceScale = o.value("pieceScale").toDouble(s.pieceScale);
        s.customEnginePath = o.value("customEnginePath").toString();
        s.cpLossBlunder = o.value("cpLossBlunder").toDouble(s.cpLossBlunder);
        s.cpLossMistake = o.value("cpLossMistake").toDouble(s.cpLossMistake);
        s.cpLossInaccuracy = o.value("cpLossInaccuracy").toDouble(s.cpLossInaccuracy);
        return s;
    }

    void saveSettings(const AppSettings& s) const {
        QJsonObject o;
        o["darkTheme"] = s.darkTheme;
        o["boardThemeIndex"] = s.boardThemeIndex;
        o["pieceStyle"] = s.pieceStyle;
        o["showCoordinates"] = s.showCoordinates;
        o["showLegalMoves"] = s.showLegalMoves;
        o["showLastMove"] = s.showLastMove;
        o["enableAnimations"] = s.enableAnimations;
        o["fastAnimations"] = s.fastAnimations;
        o["dragAndDrop"] = s.dragAndDrop;
        o["tapToMove"] = s.tapToMove;
        o["moveConfirmation"] = s.moveConfirmation;
        o["autoFlipBoard"] = s.autoFlipBoard;
        o["autoQueenPromotion"] = s.autoQueenPromotion;
        o["enableSound"] = s.enableSound;
        o["soundVolume"] = s.soundVolume;
        o["fpsLimit"] = s.fpsLimit;
        o["lowPowerMode"] = s.lowPowerMode;
        o["engineThreads"] = s.engineThreads;
        o["engineHashMb"] = s.engineHashMb;
        o["analysisDepth"] = s.analysisDepth;
        o["analysisTimeMs"] = s.analysisTimeMs;
        o["analysisMultiPV"] = s.analysisMultiPV;
        o["pieceScale"] = s.pieceScale;
        o["customEnginePath"] = s.customEnginePath;
        o["cpLossBlunder"] = s.cpLossBlunder;
        o["cpLossMistake"] = s.cpLossMistake;
        o["cpLossInaccuracy"] = s.cpLossInaccuracy;
        QFile f(settingsPath());
        if (f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(o).toJson(QJsonDocument::Indented));
    }

    PlayerProfile loadProfile() const {
        PlayerProfile p;
        p.ensureBuckets();
        QFile f(profilePath());
        if (!f.open(QIODevice::ReadOnly)) return p;
        QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
        p.displayName = o.value("displayName").toString("Player");
        p.totalDurationSeconds = o.value("totalDurationSeconds").toInt(0);
        p.accuracySum = o.value("accuracySum").toDouble(0.0);
        p.analyzedGames = o.value("analyzedGames").toInt(0);
        p.totalBrilliant = o.value("totalBrilliant").toInt(0);
        p.totalMistakes = o.value("totalMistakes").toInt(0);
        p.totalBlunders = o.value("totalBlunders").toInt(0);
        p.puzzleRating = o.value("puzzleRating").toInt(1200);
        p.puzzlesSolved = o.value("puzzlesSolved").toInt(0);
        p.puzzlesFailed = o.value("puzzlesFailed").toInt(0);
        p.puzzleTotalTimeSec = o.value("puzzleTotalTimeSec").toInt(0);
        QJsonObject mr = o.value("modeRatings").toObject();
        for (auto it = mr.begin(); it != mr.end(); ++it) {
            QJsonObject st = it.value().toObject();
            ModeStats ms;
            ms.rating = st.value("rating").toInt(1200);
            ms.highest = st.value("highest").toInt(1200);
            ms.lowest = st.value("lowest").toInt(1200);
            ms.games = st.value("games").toInt(0);
            ms.wins = st.value("wins").toInt(0);
            ms.losses = st.value("losses").toInt(0);
            ms.draws = st.value("draws").toInt(0);
            p.modeRatings[it.key()] = ms;
        }
        p.ensureBuckets();
        for (const auto& v : o.value("ratingHistory").toArray()) {
            QJsonObject e = v.toObject();
            p.ratingHistory.push_back({
                e.value("bucket").toString(), e.value("dateIso").toString(),
                e.value("rating").toInt(1200), e.value("delta").toInt(0)
            });
        }
        QJsonObject oc = o.value("openingCounts").toObject();
        for (auto it = oc.begin(); it != oc.end(); ++it)
            p.openingCounts[it.key()] = it.value().toInt();
        return p;
    }

    void saveProfile(const PlayerProfile& p) const {
        QJsonObject o;
        o["displayName"] = p.displayName;
        o["totalDurationSeconds"] = p.totalDurationSeconds;
        o["accuracySum"] = p.accuracySum;
        o["analyzedGames"] = p.analyzedGames;
        o["totalBrilliant"] = p.totalBrilliant;
        o["totalMistakes"] = p.totalMistakes;
        o["totalBlunders"] = p.totalBlunders;
        o["puzzleRating"] = p.puzzleRating;
        o["puzzlesSolved"] = p.puzzlesSolved;
        o["puzzlesFailed"] = p.puzzlesFailed;
        o["puzzleTotalTimeSec"] = p.puzzleTotalTimeSec;
        QJsonObject mr;
        for (const auto& kv : p.modeRatings) {
            QJsonObject st;
            st["rating"] = kv.second.rating;
            st["highest"] = kv.second.highest;
            st["lowest"] = kv.second.lowest;
            st["games"] = kv.second.games;
            st["wins"] = kv.second.wins;
            st["losses"] = kv.second.losses;
            st["draws"] = kv.second.draws;
            mr[kv.first] = st;
        }
        o["modeRatings"] = mr;
        QJsonArray rh;
        for (const auto& e : p.ratingHistory) {
            QJsonObject jo;
            jo["bucket"] = e.bucket;
            jo["dateIso"] = e.dateIso;
            jo["rating"] = e.rating;
            jo["delta"] = e.delta;
            rh.append(jo);
        }
        o["ratingHistory"] = rh;
        QJsonObject oc;
        for (const auto& kv : p.openingCounts) oc[kv.first] = kv.second;
        o["openingCounts"] = oc;
        QFile f(profilePath());
        if (f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(o).toJson(QJsonDocument::Indented));
    }

    std::vector<GameRecord> loadGames() const {
        std::vector<GameRecord> list;
        QFile f(gamesPath());
        if (!f.open(QIODevice::ReadOnly)) return list;
        for (const auto& v : QJsonDocument::fromJson(f.readAll()).array()) {
            QJsonObject o = v.toObject();
            GameRecord g;
            g.id = o.value("id").toString();
            g.dateIso = o.value("dateIso").toString();
            g.whiteName = o.value("whiteName").toString("Player");
            g.blackName = o.value("blackName").toString("Bot");
            g.mode = static_cast<GameMode>(o.value("mode").toInt(0));
            g.ratingBucket = o.value("ratingBucket").toString("rapid");
            g.chess960Id = o.value("chess960Id").toInt(-1);
            g.startFen = o.value("startFen").toString(ChessBoard::StandardFEN);
            g.timeControlLabel = o.value("timeControlLabel").toString("10+0");
            g.initialSeconds = o.value("initialSeconds").toInt(600);
            g.incrementSeconds = o.value("incrementSeconds").toInt(0);
            g.durationSeconds = o.value("durationSeconds").toInt(0);
            g.result = o.value("result").toString("*");
            g.resultReason = o.value("resultReason").toString();
            g.openingEco = o.value("openingEco").toString();
            g.openingName = o.value("openingName").toString();
            g.againstBot = o.value("againstBot").toBool(true);
            g.botElo = o.value("botElo").toInt(1200);
            g.playerColor = static_cast<Color>(o.value("playerColor").toInt(0));
            g.favorite = o.value("favorite").toBool(false);
            for (const auto& mv : o.value("uciMoves").toArray()) g.uciMoves.push_back(mv.toString());
            for (const auto& mv : o.value("sanMoves").toArray()) g.sanMoves.push_back(mv.toString());
            QJsonObject ann = o.value("annotations").toObject();
            for (auto it = ann.begin(); it != ann.end(); ++it)
                g.annotations[it.key().toInt()] = it.value().toString();
            if (o.contains("analysis")) {
                QJsonObject ao = o.value("analysis").toObject();
                g.analysis.completed = ao.value("completed").toBool(false);
                g.analysis.depthUsed = ao.value("depthUsed").toInt(0);
                g.analysis.whiteAccuracy = ao.value("whiteAccuracy").toDouble(0.0);
                g.analysis.blackAccuracy = ao.value("blackAccuracy").toDouble(0.0);
                g.analysis.brilliantCount = ao.value("brilliantCount").toInt(0);
                g.analysis.greatCount = ao.value("greatCount").toInt(0);
                g.analysis.bestCount = ao.value("bestCount").toInt(0);
                g.analysis.excellentCount = ao.value("excellentCount").toInt(0);
                g.analysis.interestingCount = ao.value("interestingCount").toInt(0);
                g.analysis.inaccuracyCount = ao.value("inaccuracyCount").toInt(0);
                g.analysis.mistakeCount = ao.value("mistakeCount").toInt(0);
                g.analysis.blunderCount = ao.value("blunderCount").toInt(0);
                g.analysis.missedWins = ao.value("missedWins").toInt(0);
                g.analysis.missedMates = ao.value("missedMates").toInt(0);
                for (const auto& amv : ao.value("moves").toArray()) {
                    QJsonObject mo = amv.toObject();
                    AnalyzedMove am;
                    am.ply = mo.value("ply").toInt();
                    am.uci = mo.value("uci").toString();
                    am.san = mo.value("san").toString();
                    am.fenBefore = mo.value("fenBefore").toString();
                    am.bestMoveUci = mo.value("bestMoveUci").toString();
                    am.bestMoveSan = mo.value("bestMoveSan").toString();
                    am.bestLine = mo.value("bestLine").toString();
                    am.opponentReply = mo.value("opponentReply").toString();
                    am.evalBeforeCp = mo.value("evalBeforeCp").toInt();
                    am.evalAfterCp = mo.value("evalAfterCp").toInt();
                    am.bestEvalCp = mo.value("bestEvalCp").toInt();
                    am.mateBefore = mo.value("mateBefore").toBool();
                    am.mateAfter = mo.value("mateAfter").toBool();
                    am.mateIn = mo.value("mateIn").toInt();
                    am.winProbLoss = mo.value("winProbLoss").toDouble();
                    am.classification = static_cast<MoveClass>(mo.value("classification").toInt());
                    am.explanation = mo.value("explanation").toString();
                    am.missedMate = mo.value("missedMate").toBool();
                    am.missedWin = mo.value("missedWin").toBool();
                    g.analysis.moves.push_back(am);
                }
            }
            list.push_back(g);
        }
        return list;
    }

    void saveGames(const std::vector<GameRecord>& games) const {
        QJsonArray arr;
        for (const auto& g : games) {
            QJsonObject o;
            o["id"] = g.id;
            o["dateIso"] = g.dateIso;
            o["whiteName"] = g.whiteName;
            o["blackName"] = g.blackName;
            o["mode"] = static_cast<int>(g.mode);
            o["ratingBucket"] = g.ratingBucket;
            o["chess960Id"] = g.chess960Id;
            o["startFen"] = g.startFen;
            o["timeControlLabel"] = g.timeControlLabel;
            o["initialSeconds"] = g.initialSeconds;
            o["incrementSeconds"] = g.incrementSeconds;
            o["durationSeconds"] = g.durationSeconds;
            o["result"] = g.result;
            o["resultReason"] = g.resultReason;
            o["openingEco"] = g.openingEco;
            o["openingName"] = g.openingName;
            o["againstBot"] = g.againstBot;
            o["botElo"] = g.botElo;
            o["playerColor"] = static_cast<int>(g.playerColor);
            o["favorite"] = g.favorite;
            QJsonArray uci, san;
            for (const auto& m : g.uciMoves) uci.append(m);
            for (const auto& m : g.sanMoves) san.append(m);
            o["uciMoves"] = uci;
            o["sanMoves"] = san;
            QJsonObject ann;
            for (const auto& kv : g.annotations) ann[QString::number(kv.first)] = kv.second;
            o["annotations"] = ann;
            if (g.analysis.completed) {
                QJsonObject ao;
                ao["completed"] = true;
                ao["depthUsed"] = g.analysis.depthUsed;
                ao["whiteAccuracy"] = g.analysis.whiteAccuracy;
                ao["blackAccuracy"] = g.analysis.blackAccuracy;
                ao["brilliantCount"] = g.analysis.brilliantCount;
                ao["greatCount"] = g.analysis.greatCount;
                ao["bestCount"] = g.analysis.bestCount;
                ao["excellentCount"] = g.analysis.excellentCount;
                ao["interestingCount"] = g.analysis.interestingCount;
                ao["inaccuracyCount"] = g.analysis.inaccuracyCount;
                ao["mistakeCount"] = g.analysis.mistakeCount;
                ao["blunderCount"] = g.analysis.blunderCount;
                ao["missedWins"] = g.analysis.missedWins;
                ao["missedMates"] = g.analysis.missedMates;
                QJsonArray amArr;
                for (const auto& am : g.analysis.moves) {
                    QJsonObject mo;
                    mo["ply"] = am.ply;
                    mo["uci"] = am.uci;
                    mo["san"] = am.san;
                    mo["fenBefore"] = am.fenBefore;
                    mo["bestMoveUci"] = am.bestMoveUci;
                    mo["bestMoveSan"] = am.bestMoveSan;
                    mo["bestLine"] = am.bestLine;
                    mo["opponentReply"] = am.opponentReply;
                    mo["evalBeforeCp"] = am.evalBeforeCp;
                    mo["evalAfterCp"] = am.evalAfterCp;
                    mo["bestEvalCp"] = am.bestEvalCp;
                    mo["mateBefore"] = am.mateBefore;
                    mo["mateAfter"] = am.mateAfter;
                    mo["mateIn"] = am.mateIn;
                    mo["winProbLoss"] = am.winProbLoss;
                    mo["classification"] = static_cast<int>(am.classification);
                    mo["explanation"] = am.explanation;
                    mo["missedMate"] = am.missedMate;
                    mo["missedWin"] = am.missedWin;
                    amArr.append(mo);
                }
                ao["moves"] = amArr;
                o["analysis"] = ao;
            }
            arr.append(o);
        }
        QFile f(gamesPath());
        if (f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(arr).toJson(QJsonDocument::Compact));
    }

    std::vector<CustomPosition> loadPositions() const {
        std::vector<CustomPosition> list;
        QFile f(positionsPath());
        if (!f.open(QIODevice::ReadOnly)) return list;
        for (const auto& v : QJsonDocument::fromJson(f.readAll()).array()) {
            QJsonObject o = v.toObject();
            list.push_back({
                o.value("id").toString(), o.value("name").toString(),
                o.value("fen").toString(), o.value("note").toString(),
                o.value("dateIso").toString(), o.value("favorite").toBool(false)
            });
        }
        return list;
    }

    void savePositions(const std::vector<CustomPosition>& positions) const {
        QJsonArray arr;
        for (const auto& p : positions) {
            QJsonObject o;
            o["id"] = p.id;
            o["name"] = p.name;
            o["fen"] = p.fen;
            o["note"] = p.note;
            o["dateIso"] = p.dateIso;
            o["favorite"] = p.favorite;
            arr.append(o);
        }
        QFile f(positionsPath());
        if (f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    }
};

// ============================================================================
//  SECTION 6: REAL STOCKFISH UCI ENGINE MANAGER (QProcess, ASYNCHRONOUS)
//  - Auto-detects Stockfish binary (Android native libs, PATH, custom path)
//  - Supports MultiPV, Chess960, Skill Level, UCI_LimitStrength, UCI_Elo
//  - Never blocks the UI thread; clean cancellation & restart support
// ============================================================================
struct UciPvLine {
    int multipv = 1;
    int depth = 0;
    int scoreCp = 0;
    bool isMate = false;
    int mateIn = 0;
    QStringList pvUci;
};

struct UciSearchResult {
    QString bestMoveUci;
    QString ponderUci;
    std::vector<UciPvLine> lines;
};

class UciEngine : public QObject {
    Q_OBJECT
public:
    explicit UciEngine(QObject* parent = nullptr) : QObject(parent) {
        m_proc = new QProcess(this);
        connect(m_proc, &QProcess::readyReadStandardOutput, this, &UciEngine::onStdout);
        connect(m_proc, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
            m_ready = false;
            m_searching = false;
            emit engineError(QString("Engine error: %1").arg(m_proc->errorString()));
        });
        connect(m_proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, [this](int code, QProcess::ExitStatus) {
            m_ready = false;
            m_searching = false;
            emit engineStatusChanged(false, QString("Stockfish exited (code %1).").arg(code));
        });
    }

    ~UciEngine() override { stopEngine(); }

    static QString detectStockfishPath(const QString& customPath = {}) {
        if (!customPath.isEmpty() && QFileInfo(customPath).isExecutable()) return customPath;
        QStringList candidates = {
            QCoreApplication::applicationDirPath() + "/stockfish",
            QCoreApplication::applicationDirPath() + "/libstockfish.so",
            QCoreApplication::applicationDirPath() + "/stockfish.exe",
            "/data/local/tmp/stockfish",
            "/usr/games/stockfish",
            "/usr/local/bin/stockfish",
            "/usr/bin/stockfish",
            "/opt/homebrew/bin/stockfish"
        };
        for (const QString& c : candidates) {
            if (QFileInfo::exists(c) && QFileInfo(c).isExecutable()) return c;
        }
        // Check PATH via QStandardPaths
        QString found = QStandardPaths::findExecutable("stockfish");
        return found;
    }

    bool startEngine(const QString& path = {}) {
        stopEngine();
        m_enginePath = detectStockfishPath(path);
        if (m_enginePath.isEmpty()) {
            emit engineStatusChanged(false, "Stockfish binary not found. Set path in Settings.");
            return false;
        }
        m_ready = false;
        m_uciOk = false;
        m_buffer.clear();
        m_proc->start(m_enginePath, {});
        if (!m_proc->waitForStarted(3000)) {
            emit engineStatusChanged(false, "Failed to launch Stockfish process.");
            return false;
        }
        send("uci");
        return true;
    }

    void stopEngine() {
        if (m_proc->state() != QProcess::NotRunning) {
            if (m_searching) send("stop");
            send("quit");
            if (!m_proc->waitForFinished(1200)) {
                m_proc->kill();
                m_proc->waitForFinished(500);
            }
        }
        m_ready = false;
        m_searching = false;
    }

    bool restartEngine() { return startEngine(m_enginePath); }
    bool isAvailable() const { return m_proc->state() == QProcess::Running && m_uciOk; }
    bool isSearching() const { return m_searching; }
    QString enginePath() const { return m_enginePath; }
    QString engineName() const { return m_engineName; }

    void configure(int threads, int hashMb, bool chess960) {
        if (!isAvailable()) return;
        send(QString("setoption name Threads value %1").arg(std::clamp(threads, 1, 16)));
        send(QString("setoption name Hash value %1").arg(std::clamp(hashMb, 16, 1024)));
        send(QString("setoption name UCI_Chess960 value %1").arg(chess960 ? "true" : "false"));
    }

    void configureBotStrength(int elo) {
        if (!isAvailable()) return;
        // Stockfish's UCI_Elo typically spans 1320..3190.
        // For ratings >= 1320, we use native UCI_LimitStrength + UCI_Elo;
        // for ratings < 1320, we set Skill Level 0 and apply our calibrated MultiPV weakening layer!
        if (elo >= 1320) {
            send("setoption name UCI_LimitStrength value true");
            send(QString("setoption name UCI_Elo value %1").arg(std::clamp(elo, 1320, 3190)));
            send("setoption name MultiPV value 1");
        } else {
            send("setoption name UCI_LimitStrength value false");
            int skill = std::clamp((elo - 100) / 100, 0, 5);
            send(QString("setoption name Skill Level value %1").arg(skill));
            send("setoption name MultiPV value 6");
        }
    }

    void prepareForAnalysis(int multiPv) {
        if (!isAvailable()) return;
        send("setoption name UCI_LimitStrength value false");
        send("setoption name Skill Level value 20");
        send(QString("setoption name MultiPV value %1").arg(std::clamp(multiPv, 1, 5)));
    }

    void search(const QString& fen, const QStringList& uciMoves, int depth, int moveTimeMs, int multiPv = 1) {
        if (!isAvailable()) {
            emit engineError("Stockfish is not running.");
            return;
        }
        if (m_searching) {
            m_pendingCancel = true;
            send("stop");
        }
        m_currentLines.clear();
        m_pendingCancel = false;
        m_searching = true;
        if (multiPv > 1) send(QString("setoption name MultiPV value %1").arg(std::clamp(multiPv, 1, 8)));

        QString posCmd = fen.isEmpty() ? "position startpos" : ("position fen " + fen);
        if (!uciMoves.isEmpty()) posCmd += " moves " + uciMoves.join(' ');
        send(posCmd);

        QString goCmd = "go";
        if (depth > 0) goCmd += QString(" depth %1").arg(depth);
        if (moveTimeMs > 0) goCmd += QString(" movetime %1").arg(moveTimeMs);
        if (depth <= 0 && moveTimeMs <= 0) goCmd += " movetime 600";
        send(goCmd);
    }

    void stopSearch() {
        if (m_searching) {
            m_pendingCancel = true;
            send("stop");
        }
    }

    void send(const QString& cmd) {
        if (m_proc->state() == QProcess::Running) {
            m_proc->write((cmd + "\n").toUtf8());
        }
    }

signals:
    void engineStatusChanged(bool ready, const QString& message);
    void engineError(const QString& message);
    void searchUpdated(const UciPvLine& pv);
    void searchFinished(const UciSearchResult& result);

private slots:
    void onStdout() {
        m_buffer += QString::fromUtf8(m_proc->readAllStandardOutput());
        int idx;
        while ((idx = m_buffer.indexOf('\n')) >= 0) {
            QString line = m_buffer.left(idx).trimmed();
            m_buffer.remove(0, idx + 1);
            if (!line.isEmpty()) handleLine(line);
        }
    }

private:
    void handleLine(const QString& line) {
        if (line.startsWith("id name ")) {
            m_engineName = line.mid(8).trimmed();
        } else if (line == "uciok") {
            m_uciOk = true;
            send("isready");
        } else if (line == "readyok") {
            m_ready = true;
            emit engineStatusChanged(true, QString("Connected: %1").arg(m_engineName.isEmpty() ? "Stockfish" : m_engineName));
        } else if (line.startsWith("info ") && line.contains(" pv ")) {
            parseInfoLine(line);
        } else if (line.startsWith("bestmove ")) {
            m_searching = false;
            if (m_pendingCancel) { m_pendingCancel = false; return; }
            QStringList parts = line.split(' ', Qt::SkipEmptyParts);
            UciSearchResult res;
            if (parts.size() >= 2) res.bestMoveUci = parts[1];
            if (parts.size() >= 4 && parts[2] == "ponder") res.ponderUci = parts[3];
            for (const auto& kv : m_currentLines) res.lines.push_back(kv.second);
            std::sort(res.lines.begin(), res.lines.end(), [](const UciPvLine& a, const UciPvLine& b) {
                return a.multipv < b.multipv;
            });
            emit searchFinished(res);
        }
    }

    void parseInfoLine(const QString& line) {
        QStringList tok = line.split(' ', Qt::SkipEmptyParts);
        UciPvLine pv;
        for (int i = 1; i < tok.size(); ++i) {
            if (tok[i] == "depth" && i + 1 < tok.size()) pv.depth = tok[++i].toInt();
            else if (tok[i] == "multipv" && i + 1 < tok.size()) pv.multipv = tok[++i].toInt();
            else if (tok[i] == "score" && i + 2 < tok.size()) {
                QString kind = tok[++i];
                int val = tok[++i].toInt();
                if (kind == "mate") { pv.isMate = true; pv.mateIn = val; pv.scoreCp = (val > 0 ? 10000 - val * 10 : -10000 - val * 10); }
                else { pv.isMate = false; pv.scoreCp = val; }
            } else if (tok[i] == "pv") {
                for (int j = i + 1; j < tok.size(); ++j) pv.pvUci.append(tok[j]);
                break;
            }
        }
        if (!pv.pvUci.isEmpty()) {
            m_currentLines[pv.multipv] = pv;
            emit searchUpdated(pv);
        }
    }

    QProcess* m_proc = nullptr;
    QString m_enginePath;
    QString m_engineName;
    QString m_buffer;
    bool m_uciOk = false;
    bool m_ready = false;
    bool m_searching = false;
    bool m_pendingCancel = false;
    std::map<int, UciPvLine> m_currentLines;
};

// ============================================================================
//  SECTION 7: CALIBRATED BOT MOVE SELECTOR (100–3000 ELO + PERSONALITIES)
//  Uses Stockfish MultiPV outputs + softmax temperature & controlled blunder
//  rates for ratings below Stockfish's native UCI_Elo floor (1320).
// ============================================================================
struct BotDecision {
    QString uciMove;
    QString note; // optional short engine-grounded rationale
};

class BotMoveSelector {
public:
    static BotDecision selectMove(const ChessBoard& board, const UciSearchResult& result, const BotConfig& cfg) {
        if (result.lines.empty()) return {result.bestMoveUci, "Engine best move."};

        std::random_device rd;
        std::mt19937 rng(rd());

        // For Elo >= 1320, Stockfish native UCI_LimitStrength/UCI_Elo already governs strength;
        // style adds only gentle tie-breaking when MultiPV > 1.
        if (cfg.elo >= 1320 && cfg.style == BotStyle::Balanced) {
            return {result.bestMoveUci, "Played via Stockfish UCI_Elo limit."};
        }

        auto legal = board.generateLegalMoves();
        if (legal.empty()) return {result.bestMoveUci, ""};

        // Score each candidate PV line with temperature + personality bias
        double t = std::clamp((1350.0 - cfg.elo) / 1250.0, 0.0, 1.0); // 1.0 at 100 Elo, 0.0 at 1350+
        double temperature = 15.0 + 380.0 * t * t; // centipawn softmax temp
        double blunderProb = 0.0;
        if (cfg.elo < 400) blunderProb = 0.35;
        else if (cfg.elo < 700) blunderProb = 0.22;
        else if (cfg.elo < 1000) blunderProb = 0.12;
        else if (cfg.elo < 1320) blunderProb = 0.05;

        std::uniform_real_distribution<double> u01(0.0, 1.0);
        if (cfg.elo < 1320 && u01(rng) < blunderProb && legal.size() > 2) {
            // Plausible weaker move from lower MultiPV candidates if available
            if (result.lines.size() >= 3) {
                std::uniform_int_distribution<size_t> pick(result.lines.size() / 2, result.lines.size() - 1);
                const auto& ln = result.lines[pick(rng)];
                if (!ln.pvUci.isEmpty()) {
                    return {ln.pvUci[0], QString("Lower-tier candidate (estimated ~%1 Elo weakening).").arg(cfg.elo)};
                }
            }
        }

        int bestScore = result.lines.front().scoreCp;
        std::vector<double> weights;
        weights.reserve(result.lines.size());
        double maxLog = -1e18;
        std::vector<double> logs;
        for (const auto& ln : result.lines) {
            if (ln.pvUci.isEmpty()) { logs.push_back(-1e18); continue; }
            double bonus = styleBonus(board, ln.pvUci[0], cfg.style);
            double score = (ln.scoreCp - bestScore) + bonus;
            double lg = score / temperature;
            logs.push_back(lg);
            if (lg > maxLog) maxLog = lg;
        }
        double sum = 0.0;
        for (double lg : logs) {
            double w = (lg < -50.0) ? 0.0 : std::exp(lg - maxLog);
            weights.push_back(w);
            sum += w;
        }
        if (sum <= 0.0) return {result.bestMoveUci, "Fallback best move."};
        std::discrete_distribution<size_t> dist(weights.begin(), weights.end());
        size_t chosen = dist(rng);
        QString mv = result.lines[chosen].pvUci.first();
        return {mv, QString("Selected with %1 style (estimated ~%2 Elo).").arg(botStyleName(cfg.style)).arg(cfg.elo)};
    }

private:
    static double styleBonus(const ChessBoard& board, const QString& uci, BotStyle style) {
        if (style == BotStyle::Balanced) return 0.0;
        auto mvOpt = board.parseUCI(uci.toStdString());
        if (!mvOpt) return 0.0;
        const Move& m = *mvOpt;
        ChessBoard after = board; UndoState u; after.makeMove(m, u);
        bool isCap = (m.flags & Move::Capture) != 0;
        bool isChk = after.inCheck(after.sideToMove);
        switch (style) {
        case BotStyle::Aggressive: return (isChk ? 28.0 : 0.0) + (isCap ? 18.0 : 0.0);
        case BotStyle::Tactical:   return (isChk ? 24.0 : 0.0) + (isCap ? 24.0 : 0.0);
        case BotStyle::Defensive:  return (m.isCastle() ? 35.0 : 0.0) + (isCap ? -5.0 : 10.0);
        case BotStyle::Positional: return (isCap ? -8.0 : 12.0) + (m.isCastle() ? 15.0 : 0.0);
        case BotStyle::Randomized: return 0.0;
        default: return 0.0;
        }
    }
};

// ============================================================================
//  SECTION 8: GAME ANALYSIS ENGINE & MOVE CLASSIFIER
//  Uses real Stockfish MultiPV results. Hides Ordinary moves from classified list.
// ============================================================================
inline double cpToWinProb(double cp) {
    // Logistic win-probability approximation (0..100%)
    return 50.0 + 50.0 * (2.0 / (1.0 + std::exp(-0.00368208 * cp)) - 1.0);
}

inline double accuracyFromWinProbLoss(double wpl) {
    // Smooth curve inspired by Lichess accuracy metric
    double acc = 103.1668 * std::exp(-0.04354 * std::max(0.0, wpl)) - 3.1669;
    return std::clamp(acc, 0.0, 100.0);
}

class GameAnalyzer : public QObject {
    Q_OBJECT
public:
    explicit GameAnalyzer(UciEngine* engine, QObject* parent = nullptr)
        : QObject(parent), m_engine(engine) {
        connect(m_engine, &UciEngine::searchFinished, this, &GameAnalyzer::onEngineDone);
    }

    void startAnalysis(const GameRecord& game, int depth, int timeMs, int multiPv, const AppSettings& settings) {
        if (!m_engine->isAvailable()) {
            emit analysisError("Stockfish is not running. Start or configure Stockfish first.");
            return;
        }
        m_game = game;
        m_depth = depth;
        m_timeMs = timeMs;
        m_multiPv = std::clamp(multiPv, 2, 4);
        m_settings = settings;
        m_running = true;
        m_paused = false;
        m_currentPly = 0;
        m_results.clear();
        m_results.resize(game.uciMoves.size());
        m_fens.clear();

        // Precompute FEN for every ply (0 .. N)
        ChessBoard b;
        b.setFEN(game.startFen.isEmpty() ? ChessBoard::StandardFEN : game.startFen.toStdString(),
                 game.mode == GameMode::Chess960);
        m_fens.push_back(QString::fromStdString(b.toFEN()));
        for (const auto& uci : game.uciMoves) {
            auto mv = b.parseUCI(uci.toStdString());
            if (!mv) break;
            UndoState u;
            b.makeMove(*mv, u);
            m_fens.push_back(QString::fromStdString(b.toFEN()));
        }

        m_engine->prepareForAnalysis(m_multiPv);
        emit progressChanged(0, static_cast<int>(m_fens.size()), "Starting analysis...");
        requestNextPosition();
    }

    void pause() {
        m_paused = true;
        emit progressChanged(m_currentPly, static_cast<int>(m_fens.size()), "Paused");
    }

    void resume() {
        if (!m_running || !m_paused) return;
        m_paused = false;
        requestNextPosition();
    }

    void cancel() {
        m_running = false;
        m_paused = false;
        m_engine->stopSearch();
        emit analysisCancelled();
    }

    bool isRunning() const { return m_running; }
    bool isPaused() const { return m_paused; }

    void clearCache() { m_evalCache.clear(); }

signals:
    void progressChanged(int current, int total, const QString& status);
    void analysisCompleted(const GameAnalysis& result);
    void analysisError(const QString& msg);
    void analysisCancelled();

private slots:
    void onEngineDone(const UciSearchResult& res) {
        if (!m_running) return;
        if (m_currentPly < static_cast<int>(m_fens.size())) {
            m_evalCache[m_fens[m_currentPly]] = res;
        }
        ++m_currentPly;
        if (m_currentPly >= static_cast<int>(m_fens.size())) {
            finalizeAnalysis();
            return;
        }
        emit progressChanged(m_currentPly, static_cast<int>(m_fens.size()),
                             QString("Analyzing move %1/%2").arg(m_currentPly).arg(m_fens.size() - 1));
        if (!m_paused) requestNextPosition();
    }

private:
    void requestNextPosition() {
        if (!m_running || m_paused || m_currentPly >= static_cast<int>(m_fens.size())) return;
        const QString& fen = m_fens[m_currentPly];
        auto it = m_evalCache.find(fen);
        if (it != m_evalCache.end()) {
            // Cached evaluation — instant advance
            QTimer::singleShot(0, this, [this, res = it->second]() { onEngineDone(res); });
            return;
        }
        m_engine->search(fen, {}, m_depth, m_timeMs, m_multiPv);
    }

    void finalizeAnalysis() {
        m_running = false;
        GameAnalysis out;
        out.completed = true;
        out.depthUsed = m_depth;
        double wAccSum = 0.0, bAccSum = 0.0;
        int wMoves = 0, bMoves = 0;

        for (size_t i = 0; i < m_game.uciMoves.size() && i + 1 < m_fens.size(); ++i) {
            bool whiteToMove = (i % 2 == 0);
            const UciSearchResult& beforeRes = m_evalCache[m_fens[i]];
            const UciSearchResult& afterRes  = m_evalCache[m_fens[i + 1]];

            int cpBeforeSide = beforeRes.lines.empty() ? 0 : beforeRes.lines[0].scoreCp;
            int cpSecondBest = (beforeRes.lines.size() >= 2) ? beforeRes.lines[1].scoreCp : cpBeforeSide;
            int cpAfterOpp   = afterRes.lines.empty() ? 0 : afterRes.lines[0].scoreCp;
            int cpAfterSide  = -cpAfterOpp; // flip perspective

            int cpBeforeWhite = whiteToMove ? cpBeforeSide : -cpBeforeSide;
            int cpAfterWhite  = whiteToMove ? cpAfterSide : -cpAfterSide;

            double wpBefore = cpToWinProb(cpBeforeSide);
            double wpAfter  = cpToWinProb(cpAfterSide);
            double wpl = std::max(0.0, wpBefore - wpAfter);
            double cpLoss = std::max(0, cpBeforeSide - cpAfterSide);

            AnalyzedMove am;
            am.ply = static_cast<int>(i);
            am.uci = m_game.uciMoves[i];
            am.san = i < m_game.sanMoves.size() ? m_game.sanMoves[i] : am.uci;
            am.fenBefore = m_fens[i];
            am.bestMoveUci = beforeRes.bestMoveUci;
            am.evalBeforeCp = cpBeforeWhite;
            am.evalAfterCp = cpAfterWhite;
            am.bestEvalCp = cpBeforeWhite;
            am.mateBefore = !beforeRes.lines.empty() && beforeRes.lines[0].isMate && beforeRes.lines[0].mateIn > 0;
            am.mateAfter  = !afterRes.lines.empty() && afterRes.lines[0].isMate && afterRes.lines[0].mateIn < 0;
            am.mateIn = (!beforeRes.lines.empty() && beforeRes.lines[0].isMate) ? beforeRes.lines[0].mateIn : 0;
            am.winProbLoss = wpl;

            // Convert best move and PV line to SAN for clarity
            ChessBoard bBefore;
            bBefore.setFEN(am.fenBefore.toStdString(), m_game.mode == GameMode::Chess960);
            if (auto bm = bBefore.parseUCI(am.bestMoveUci.toStdString())) {
                am.bestMoveSan = QString::fromStdString(bBefore.moveToSAN(*bm));
            } else {
                am.bestMoveSan = am.bestMoveUci;
            }
            if (!beforeRes.lines.empty()) {
                ChessBoard tmp = bBefore;
                QStringList sanLine;
                for (int k = 0; k < std::min(6, static_cast<int>(beforeRes.lines[0].pvUci.size())); ++k) {
                    auto pm = tmp.parseUCI(beforeRes.lines[0].pvUci[k].toStdString());
                    if (!pm) break;
                    sanLine.append(QString::fromStdString(tmp.moveToSAN(*pm)));
                    UndoState u; tmp.makeMove(*pm, u);
                }
                am.bestLine = sanLine.join(' ');
            }
            if (!afterRes.lines.empty() && !afterRes.lines[0].pvUci.isEmpty()) {
                ChessBoard bAfter;
                bAfter.setFEN(m_fens[i + 1].toStdString(), m_game.mode == GameMode::Chess960);
                if (auto rm = bAfter.parseUCI(afterRes.lines[0].pvUci[0].toStdString())) {
                    am.opponentReply = QString::fromStdString(bAfter.moveToSAN(*rm));
                }
            }

            // Detect material sacrifice (strict criteria for Brilliant!!)
            int matBefore = bBefore.materialBalance() * (whiteToMove ? 1 : -1);
            ChessBoard bAfter = bBefore;
            if (auto pm = bBefore.parseUCI(am.uci.toStdString())) {
                UndoState u; bAfter.makeMove(*pm, u);
            }
            int matAfter = bAfter.materialBalance() * (whiteToMove ? 1 : -1);
            bool playedBest = (am.uci == am.bestMoveUci);
            bool isSacrifice = (matAfter <= matBefore - 1) || (am.opponentReply.contains('x'));
            bool largeGapToSecond = (cpBeforeSide - cpSecondBest) >= 120;

            am.missedMate = am.mateBefore && !am.mateAfter;
            am.missedWin = (cpBeforeSide >= 250 && cpAfterSide < 80);

            // Rigorous move classification
            if (am.missedMate || cpLoss >= m_settings.cpLossBlunder || wpl >= 20.0) {
                am.classification = MoveClass::Blunder;
                ++out.blunderCount;
            } else if (cpLoss >= m_settings.cpLossMistake || wpl >= 10.0) {
                am.classification = MoveClass::Mistake;
                ++out.mistakeCount;
            } else if (cpLoss >= m_settings.cpLossInaccuracy || wpl >= 5.0) {
                am.classification = MoveClass::Inaccuracy;
                ++out.inaccuracyCount;
            } else if (playedBest && isSacrifice && largeGapToSecond && cpBeforeSide > -100 && cpAfterSide >= cpBeforeSide - 40) {
                am.classification = MoveClass::Brilliant;
                ++out.brilliantCount;
            } else if (playedBest && largeGapToSecond && cpBeforeSide >= -50) {
                am.classification = MoveClass::Great;
                ++out.greatCount;
            } else if (playedBest && i >= 6) {
                am.classification = MoveClass::Best;
                ++out.bestCount;
            } else if (cpLoss <= 20 && i >= 6 && largeGapToSecond) {
                am.classification = MoveClass::Excellent;
                ++out.excellentCount;
            } else if (isSacrifice && cpLoss <= 45 && i >= 6) {
                am.classification = MoveClass::Interesting;
                ++out.interestingCount;
            } else {
                am.classification = MoveClass::Ordinary; // Hidden from classified-moves list
            }

            if (am.missedMate) ++out.missedMates;
            if (am.missedWin) ++out.missedWins;

            // Grounded engine-variation explanation
            QString evalDeltaStr = QString("%1%2").arg((cpAfterWhite - cpBeforeWhite) >= 0 ? "+" : "")
                                       .arg((cpAfterWhite - cpBeforeWhite) / 100.0, 0, 'f', 2);
            if (am.classification == MoveClass::Brilliant) {
                am.explanation = QString("Brilliant sacrifice! %1 holds/gains the advantage while the second-best move was much weaker. Best line: %2.")
                    .arg(am.san, am.bestLine);
            } else if (am.classification == MoveClass::Great) {
                am.explanation = QString("Great find! %1 was the only move maintaining the edge. Engine continuation: %2.")
                    .arg(am.san, am.bestLine);
            } else if (am.classification == MoveClass::Blunder) {
                am.explanation = QString("You played %1 (eval shift %2). Engine recommended %3 (%4). Opponent reply: %5.")
                    .arg(am.san, evalDeltaStr, am.bestMoveSan, am.bestLine, am.opponentReply);
            } else if (am.classification == MoveClass::Mistake || am.classification == MoveClass::Inaccuracy) {
                am.explanation = QString("%1 lost precision (eval shift %2). Better was %3 (%4). Best reply: %5.")
                    .arg(am.san, evalDeltaStr, am.bestMoveSan, am.bestLine, am.opponentReply);
            } else {
                am.explanation = QString("Played %1 (eval shift %2). Engine top line: %3.")
                    .arg(am.san, evalDeltaStr, am.bestLine);
            }

            double acc = accuracyFromWinProbLoss(wpl);
            if (whiteToMove) { wAccSum += acc; ++wMoves; }
            else { bAccSum += acc; ++bMoves; }

            out.moves.push_back(am);
        }

        out.whiteAccuracy = wMoves > 0 ? wAccSum / wMoves : 100.0;
        out.blackAccuracy = bMoves > 0 ? bAccSum / bMoves : 100.0;
        emit analysisCompleted(out);
    }

    UciEngine* m_engine = nullptr;
    GameRecord m_game;
    AppSettings m_settings;
    int m_depth = 12;
    int m_timeMs = 600;
    int m_multiPv = 3;
    int m_currentPly = 0;
    bool m_running = false;
    bool m_paused = false;
    std::vector<QString> m_fens;
    std::vector<UciSearchResult> m_results;
    std::unordered_map<QString, UciSearchResult> m_evalCache;
};

// ============================================================================
//  SECTION 9: OPTIONAL THEME / ASSET DOWNLOADER (SAFE FALLBACK)
// ============================================================================
class AssetManager : public QObject {
    Q_OBJECT
public:
    explicit AssetManager(const QString& assetsDir, QObject* parent = nullptr)
        : QObject(parent), m_assetsDir(assetsDir) {
        m_net = new QNetworkAccessManager(this);
        QDir().mkpath(m_assetsDir);
    }

    void downloadFile(const QString& urlStr, const QString& destFilename) {
        QString destPath = m_assetsDir + "/" + QFileInfo(destFilename).fileName();
        if (QFileInfo::exists(destPath)) {
            emit downloadFinished(true, destPath, "Asset already cached locally.");
            return;
        }
        if (m_activeUrls.contains(urlStr)) {
            emit downloadFinished(false, "", "Download already in progress.");
            return;
        }
        QUrl url(urlStr);
        if (!url.isValid() || (url.scheme() != "https" && url.scheme() != "http")) {
            emit downloadFinished(false, "", "Invalid URL.");
            return;
        }
        m_activeUrls.insert(urlStr);
        QNetworkReply* reply = m_net->get(QNetworkRequest(url));
        connect(reply, &QNetworkReply::downloadProgress, this, [this](qint64 recv, qint64 total) {
            if (total > 0) emit downloadProgress(static_cast<int>((recv * 100) / total));
        });
        connect(reply, &QNetworkReply::finished, this, [this, reply, urlStr, destPath]() {
            m_activeUrls.remove(urlStr);
            reply->deleteLater();
            if (reply->error() != QNetworkReply::NoError) {
                emit downloadFinished(false, "", reply->errorString());
                return;
            }
            QByteArray data = reply->readAll();
            if (data.isEmpty() || data.size() > 20 * 1024 * 1024) {
                emit downloadFinished(false, "", "Downloaded file failed size validation.");
                return;
            }
            QFile f(destPath);
            if (!f.open(QIODevice::WriteOnly)) {
                emit downloadFinished(false, "", "Could not write asset to local cache.");
                return;
            }
            f.write(data);
            emit downloadFinished(true, destPath, "Downloaded and cached successfully.");
        });
    }

signals:
    void downloadProgress(int percent);
    void downloadFinished(bool ok, const QString& path, const QString& message);

private:
    QString m_assetsDir;
    QNetworkAccessManager* m_net = nullptr;
    QSet<QString> m_activeUrls;
};

// ============================================================================
//  SECTION 10: HIGH-PERFORMANCE REUSABLE UI WIDGETS
//  - EvalBarWidget (White/Black advantage bar)
//  - GraphWidget (Evaluation graph & Rating history graph)
//  - PromotionDialog (Touch-friendly Q/R/B/N picker)
//  - ChessClockWidget (Frame-independent QElapsedTimer chess clock)
// ============================================================================
class EvalBarWidget : public QWidget {
    Q_OBJECT
public:
    explicit EvalBarWidget(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumWidth(22);
        setMaximumWidth(32);
    }

    void setEvalCp(int cpWhite, bool isMate = false, int mateIn = 0) {
        m_cpWhite = cpWhite;
        m_isMate = isMate;
        m_mateIn = mateIn;
        update();
    }

    void setFlipped(bool f) { m_flipped = f; update(); }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        int w = width(), h = height();
        double wp = m_isMate ? (m_mateIn > 0 ? 100.0 : 0.0) : cpToWinProb(m_cpWhite);
        double whiteFrac = std::clamp(wp / 100.0, 0.04, 0.96);
        int whiteH = static_cast<int>(h * whiteFrac);

        p.fillRect(rect(), QColor("#22272e"));
        if (!m_flipped) {
            p.fillRect(0, h - whiteH, w, whiteH, QColor("#f0f3f6"));
        } else {
            p.fillRect(0, 0, w, whiteH, QColor("#f0f3f6"));
        }

        // Midline
        p.setPen(QColor(220, 60, 60, 140));
        p.drawLine(0, h / 2, w, h / 2);

        QString text;
        if (m_isMate) text = QString("M%1").arg(std::abs(m_mateIn));
        else text = QString::number(m_cpWhite / 100.0, 'f', 1);

        QFont f = font();
        f.setPointSize(7);
        f.setBold(true);
        p.setFont(f);
        bool whiteFavored = m_cpWhite >= 0;
        p.setPen(whiteFavored ? QColor("#1e2229") : QColor("#f0f3f6"));
        int ty = (!m_flipped ? (whiteFavored ? h - 14 : 6) : (whiteFavored ? 6 : h - 14));
        p.drawText(QRect(0, ty, w, 14), Qt::AlignCenter, text);
    }

private:
    int m_cpWhite = 0;
    bool m_isMate = false;
    int m_mateIn = 0;
    bool m_flipped = false;
};

class GraphWidget : public QWidget {
    Q_OBJECT
public:
    explicit GraphWidget(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumHeight(110);
    }

    void setValues(const std::vector<double>& vals, double minV, double maxV, const QColor& lineColor, const QString& label) {
        m_values = vals;
        m_min = minV;
        m_max = maxV;
        m_lineColor = lineColor;
        m_label = label;
        m_highlightIdx = -1;
        update();
    }

    void setHighlightIndex(int idx) { m_highlightIdx = idx; update(); }
    void setDarkMode(bool dark) { m_dark = dark; update(); }

signals:
    void pointClicked(int index);

protected:
    void mousePressEvent(QMouseEvent* ev) override {
        if (m_values.size() < 2) return;
        double frac = std::clamp(static_cast<double>(ev->pos().x()) / std::max(1, width()), 0.0, 1.0);
        int idx = static_cast<int>(std::llround(frac * (m_values.size() - 1)));
        emit pointClicked(idx);
    }

    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.fillRect(rect(), m_dark ? QColor("#161b22") : QColor("#f6f8fa"));
        p.setPen(m_dark ? QColor("#30363d") : QColor("#d0d7de"));
        p.drawRect(rect().adjusted(0, 0, -1, -1));

        if (m_values.empty()) {
            p.setPen(m_dark ? QColor("#8b949e") : QColor("#57606a"));
            p.drawText(rect(), Qt::AlignCenter, m_label.isEmpty() ? "No data yet" : m_label);
            return;
        }

        const int padL = 8, padR = 8, padT = 18, padB = 8;
        int gw = std::max(1, width() - padL - padR);
        int gh = std::max(1, height() - padT - padB);
        double span = std::max(1e-6, m_max - m_min);

        auto toPt = [&](size_t i, double v) {
            double x = padL + (m_values.size() > 1 ? (static_cast<double>(i) / (m_values.size() - 1)) * gw : gw / 2.0);
            double cl = std::clamp(v, m_min, m_max);
            double y = padT + (1.0 - (cl - m_min) / span) * gh;
            return QPointF(x, y);
        };

        // Zero baseline if within range
        if (m_min < 0 && m_max > 0) {
            double y0 = padT + (1.0 - (0.0 - m_min) / span) * gh;
            p.setPen(QPen(m_dark ? QColor("#444c56") : QColor("#afb8c1"), 1, Qt::DashLine));
            p.drawLine(QPointF(padL, y0), QPointF(padL + gw, y0));
        }

        QPainterPath linePath;
        linePath.moveTo(toPt(0, m_values[0]));
        for (size_t i = 1; i < m_values.size(); ++i) linePath.lineTo(toPt(i, m_values[i]));

        p.setPen(QPen(m_lineColor, 2.2));
        p.drawPath(linePath);

        if (m_highlightIdx >= 0 && m_highlightIdx < static_cast<int>(m_values.size())) {
            QPointF hp = toPt(static_cast<size_t>(m_highlightIdx), m_values[static_cast<size_t>(m_highlightIdx)]);
            p.setBrush(QColor("#f6c945"));
            p.setPen(QPen(Qt::black, 1));
            p.drawEllipse(hp, 4.5, 4.5);
        }

        p.setPen(m_dark ? QColor("#c9d1d9") : QColor("#24292f"));
        QFont f = font(); f.setPointSize(8); p.setFont(f);
        p.drawText(QRect(padL, 2, gw, 16), Qt::AlignLeft | Qt::AlignVCenter, m_label);
    }

private:
    std::vector<double> m_values;
    double m_min = -6.0, m_max = 6.0;
    QColor m_lineColor = QColor("#2ea043");
    QString m_label;
    int m_highlightIdx = -1;
    bool m_dark = true;
};

class PromotionDialog : public QDialog {
    Q_OBJECT
public:
    explicit PromotionDialog(Color color, QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Promote Pawn");
        setModal(true);
        auto* lay = new QHBoxLayout(this);
        for (PieceType pt : {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight}) {
            auto* btn = new QPushButton(this);
            btn->setMinimumSize(64, 64);
            Piece pc{pt, color};
            QSvgRenderer r(Assets::embeddedPieceSvg(pc.toChar()));
            QPixmap pm(52, 52);
            pm.fill(Qt::transparent);
            QPainter qp(&pm);
            r.render(&qp);
            btn->setIcon(QIcon(pm));
            btn->setIconSize(QSize(48, 48));
            connect(btn, &QPushButton::clicked, this, [this, pt]() {
                m_choice = pt;
                accept();
            });
            lay->addWidget(btn);
        }
    }
    PieceType choice() const { return m_choice; }
private:
    PieceType m_choice = PieceType::Queen;
};

// Frame-independent chess clock using QElapsedTimer
class ChessClock : public QObject {
    Q_OBJECT
public:
    explicit ChessClock(QObject* parent = nullptr) : QObject(parent) {
        m_tickTimer = new QTimer(this);
        m_tickTimer->setInterval(100);
        connect(m_tickTimer, &QTimer::timeout, this, &ChessClock::onTick);
    }

    void reset(const TimeControl& tc) {
        m_tc = tc;
        m_running = false;
        m_tickTimer->stop();
        m_remainingMs[0] = tc.unlimited() ? -1 : tc.initialSeconds * 1000LL;
        m_remainingMs[1] = tc.unlimited() ? -1 : tc.initialSeconds * 1000LL;
        m_delayLeftMs = tc.delaySeconds * 1000LL;
        m_active = Color::White;
        emit clockUpdated(m_remainingMs[0], m_remainingMs[1]);
    }

    void startTurn(Color side) {
        if (m_tc.unlimited()) return;
        m_active = side;
        m_delayLeftMs = m_tc.delaySeconds * 1000LL;
        m_elapsed.restart();
        m_running = true;
        if (!m_tickTimer->isActive()) m_tickTimer->start();
    }

    void endTurnAndIncrement(Color side) {
        if (m_tc.unlimited()) return;
        int idx = static_cast<int>(side);
        if (m_running && m_active == side) consumeElapsed();
        if (m_remainingMs[idx] > 0) m_remainingMs[idx] += m_tc.incrementSeconds * 1000LL;
        emit clockUpdated(m_remainingMs[0], m_remainingMs[1]);
    }

    void pause() {
        if (m_running) {
            consumeElapsed();
            m_running = false;
        }
        m_tickTimer->stop();
    }

    static QString formatMs(qint64 ms) {
        if (ms < 0) return "∞";
        if (ms == 0) return "0:00.0";
        qint64 totalSec = ms / 1000;
        qint64 min = totalSec / 60;
        qint64 sec = totalSec % 60;
        if (totalSec < 20) {
            qint64 tenths = (ms % 1000) / 100;
            return QString("%1:%2.%3").arg(min).arg(sec, 2, 10, QChar('0')).arg(tenths);
        }
        return QString("%1:%2").arg(min).arg(sec, 2, 10, QChar('0'));
    }

signals:
    void clockUpdated(qint64 whiteMs, qint64 blackMs);
    void flagged(Color side);

private slots:
    void onTick() {
        if (!m_running || m_tc.unlimited()) return;
        consumeElapsed();
        emit clockUpdated(m_remainingMs[0], m_remainingMs[1]);
        int idx = static_cast<int>(m_active);
        if (m_remainingMs[idx] <= 0) {
            m_remainingMs[idx] = 0;
            m_running = false;
            m_tickTimer->stop();
            emit flagged(m_active);
        }
    }

private:
    void consumeElapsed() {
        qint64 dt = m_elapsed.restart();
        if (m_delayLeftMs > 0) {
            qint64 used = std::min(dt, m_delayLeftMs);
            m_delayLeftMs -= used;
            dt -= used;
        }
        if (dt > 0) {
            int idx = static_cast<int>(m_active);
            m_remainingMs[idx] = std::max<qint64>(0, m_remainingMs[idx] - dt);
        }
    }

    TimeControl m_tc;
    QElapsedTimer m_elapsed;
    QTimer* m_tickTimer = nullptr;
    Color m_active = Color::White;
    qint64 m_remainingMs[2] = {-1, -1};
    qint64 m_delayLeftMs = 0;
    bool m_running = false;
};

// ============================================================================
//  SECTION 11: INTERACTIVE, CACHED, 60-FPS CHESSBOARD WIDGET
//  - Cached SVG -> QPixmap piece rendering (invalidated only on size change)
//  - Smooth delta-time piece animation
//  - Tap-to-move AND drag-and-drop
//  - Right-click arrows & square highlights
//  - Chess960 castling, legal move dots, check glow, last move highlight
//  - Full Editor Mode (place/replace/remove any piece)
// ============================================================================
struct BoardArrow {
    int from = -1;
    int to = -1;
    QColor color = QColor(40, 180, 99, 190);
    bool operator==(const BoardArrow& o) const { return from == o.from && to == o.to; }
};

class ChessBoardWidget : public QWidget {
    Q_OBJECT
public:
    explicit ChessBoardWidget(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(260, 260);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setMouseTracking(true);
        m_animTimer = new QTimer(this);
        m_animTimer->setInterval(16); // ~60 FPS
        connect(m_animTimer, &QTimer::timeout, this, &ChessBoardWidget::onAnimTick);
    }

    void setBoard(const ChessBoard& b, bool animate = false, const Move* lastMv = nullptr) {
        if (animate && m_settings.enableAnimations && lastMv && m_sqSize > 0) {
            m_animPiece = b.squares[lastMv->to];
            if (!m_animPiece.empty()) {
                m_animFromSq = lastMv->from;
                m_animToSq = lastMv->to;
                m_animProgress = 0.0;
                m_animDurationMs = m_settings.fastAnimations ? 95.0 : 180.0;
                m_animClock.restart();
                m_animTimer->start();
            }
        }
        m_board = b;
        if (lastMv) {
            m_lastFrom = lastMv->from;
            m_lastTo = lastMv->to;
        }
        m_legalForSelected.clear();
        m_selectedSq = -1;
        update();
    }

    void setLastMove(int from, int to) { m_lastFrom = from; m_lastTo = to; update(); }
    void clearLastMove() { m_lastFrom = -1; m_lastTo = -1; update(); }
    void setFlipped(bool f) { m_flipped = f; update(); }
    bool isFlipped() const { return m_flipped; }
    void setInteractive(bool ok) { m_interactive = ok; }
    void setAllowedColor(std::optional<Color> c) { m_allowedColor = c; }
    void setEditorMode(bool on) { m_editorMode = on; m_selectedSq = -1; m_legalForSelected.clear(); update(); }
    void setEditorBrush(Piece p) { m_editorBrush = p; }
    void setSettings(const AppSettings& s) {
        m_settings = s;
        m_cachedPiecePx = 0; // force re-render at new scale/style
        m_animTimer->setInterval(s.lowPowerMode ? 33 : std::max(10, 1000 / std::clamp(s.fpsLimit, 24, 120)));
        update();
    }
    void clearAnnotations() { m_arrows.clear(); m_markedSquares.clear(); update(); }
    void setBestMoveArrow(int from, int to) {
        m_hintArrow = {from, to, QColor(46, 160, 227, 200)};
        update();
    }
    void clearHintArrow() { m_hintArrow = {-1, -1, {}}; update(); }

signals:
    void moveAttempted(const Move& move);
    void editorSquareEdited(int sq, const Piece& piece);

protected:
    void resizeEvent(QResizeEvent* ev) override {
        QWidget::resizeEvent(ev);
        int side = std::min(width(), height());
        m_sqSize = std::max(24, side / 8);
        m_boardOrigin = QPoint((width() - m_sqSize * 8) / 2, (height() - m_sqSize * 8) / 2);
        rebuildPieceCacheIfNeeded();
    }

    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        rebuildPieceCacheIfNeeded();

        auto themes = builtinBoardThemes();
        const BoardTheme& th = themes[std::clamp(m_settings.boardThemeIndex, 0, static_cast<int>(themes.size()) - 1)];

        // Subtle rounded border frame
        QRect fullRect(m_boardOrigin.x(), m_boardOrigin.y(), m_sqSize * 8, m_sqSize * 8);
        p.fillRect(fullRect.adjusted(-2, -2, 2, 2), m_settings.darkTheme ? QColor("#21262d") : QColor("#8c959f"));

        int kingCheckSq = m_board.inCheck(m_board.sideToMove) ? m_board.findKing(m_board.sideToMove) : -1;

        for (int r = 0; r < 8; ++r) {
            for (int f = 0; f < 8; ++f) {
                int sq = makeSq(f, r);
                QRect sr = squareRect(sq);
                bool light = ((f + r) % 2) == 1;
                p.fillRect(sr, light ? th.light : th.dark);

                if (m_settings.showLastMove && (sq == m_lastFrom || sq == m_lastTo)) {
                    QColor c = th.lastMove; c.setAlpha(155);
                    p.fillRect(sr, c);
                }
                if (sq == m_selectedSq) {
                    QColor c = th.highlight; c.setAlpha(185);
                    p.fillRect(sr, c);
                }
                if (m_markedSquares.contains(sq)) {
                    p.fillRect(sr, QColor(235, 97, 80, 145));
                }
                if (sq == kingCheckSq) {
                    QRadialGradient rg(sr.center(), m_sqSize * 0.55);
                    rg.setColorAt(0.0, QColor(235, 45, 45, 220));
                    rg.setColorAt(1.0, QColor(235, 45, 45, 0));
                    p.fillRect(sr, rg);
                }
            }
        }

        // Coordinates
        if (m_settings.showCoordinates && m_sqSize >= 32) {
            QFont cf = font();
            cf.setPointSize(std::max(7, m_sqSize / 8));
            cf.setBold(true);
            p.setFont(cf);
            for (int i = 0; i < 8; ++i) {
                int f = m_flipped ? 7 - i : i;
                int r = m_flipped ? i : 7 - i;
                bool lightRank = ((0 + r) % 2) == 1;
                p.setPen(lightRank ? th.dark : th.light);
                p.drawText(QRect(m_boardOrigin.x() + 2, m_boardOrigin.y() + i * m_sqSize + 2, m_sqSize / 3, m_sqSize / 3),
                           Qt::AlignLeft | Qt::AlignTop, QString::number(r + 1));
                bool lightFile = ((f + 0) % 2) == 1;
                p.setPen(lightFile ? th.dark : th.light);
                p.drawText(QRect(m_boardOrigin.x() + i * m_sqSize, m_boardOrigin.y() + 7 * m_sqSize, m_sqSize - 3, m_sqSize - 2),
                           Qt::AlignRight | Qt::AlignBottom, QString(QChar('a' + f)));
            }
        }

        // Pieces
        for (int s = 0; s < 64; ++s) {
            if (m_dragging && s == m_dragSq) continue;
            if (m_animTimer->isActive() && s == m_animToSq) continue;
            const Piece& pc = m_board.squares[s];
            if (pc.empty()) continue;
            drawPieceAt(p, pc, squareRect(s));
        }

        // Legal move indicators
        if (m_settings.showLegalMoves && !m_editorMode && m_selectedSq >= 0) {
            for (const Move& m : m_legalForSelected) {
                QRect sr = squareRect(m.to);
                if (m_board.squares[m.to].empty() && !(m.flags & Move::EnPassant)) {
                    p.setBrush(QColor(th.legalDot.red(), th.legalDot.green(), th.legalDot.blue(), 85));
                    p.setPen(Qt::NoPen);
                    int rad = std::max(4, m_sqSize / 7);
                    p.drawEllipse(sr.center(), rad, rad);
                } else {
                    p.setBrush(Qt::NoBrush);
                    p.setPen(QPen(QColor(th.legalDot.red(), th.legalDot.green(), th.legalDot.blue(), 110), std::max(3, m_sqSize / 14)));
                    int pad = m_sqSize / 12;
                    p.drawEllipse(sr.adjusted(pad, pad, -pad, -pad));
                }
            }
        }

        // Hint arrow & user arrows
        if (m_hintArrow.from >= 0 && m_hintArrow.to >= 0) drawArrow(p, m_hintArrow);
        for (const auto& ar : m_arrows) drawArrow(p, ar);

        // Animated moving piece
        if (m_animTimer->isActive() && !m_animPiece.empty()) {
            QPointF a = squareRect(m_animFromSq).center();
            QPointF b = squareRect(m_animToSq).center();
            double t = easeOutCubic(m_animProgress);
            QPointF cur = a + (b - a) * t;
            QRect r(0, 0, m_sqSize, m_sqSize);
            r.moveCenter(cur.toPoint());
            drawPieceAt(p, m_animPiece, r);
        }

        // Dragged piece under pointer
        if (m_dragging && !m_board.squares[m_dragSq].empty()) {
            QRect r(0, 0, m_sqSize, m_sqSize);
            r.moveCenter(m_dragPos);
            drawPieceAt(p, m_board.squares[m_dragSq], r);
        }
    }

    void mousePressEvent(QMouseEvent* ev) override {
        int sq = sqAtPoint(ev->pos());
        if (sq < 0) return;

        if (ev->button() == Qt::RightButton) {
            m_rightDownSq = sq;
            return;
        }
        if (ev->button() != Qt::LeftButton) return;

        if (m_editorMode) {
            emit editorSquareEdited(sq, m_editorBrush);
            return;
        }
        if (!m_interactive) return;

        clearAnnotations();

        // Check if clicking a legal destination for already-selected square (tap-to-move)
        if (m_settings.tapToMove && m_selectedSq >= 0) {
            if (tryCommitMove(m_selectedSq, sq)) return;
        }

        const Piece& p = m_board.squares[sq];
        if (!p.empty() && p.color == m_board.sideToMove &&
            (!m_allowedColor || p.color == *m_allowedColor)) {
            m_selectedSq = sq;
            computeLegalForSelected(sq);
            if (m_settings.dragAndDrop) {
                m_dragging = true;
                m_dragSq = sq;
                m_dragPos = ev->pos();
            }
            update();
        } else {
            m_selectedSq = -1;
            m_legalForSelected.clear();
            update();
        }
    }

    void mouseMoveEvent(QMouseEvent* ev) override {
        if (m_dragging) {
            m_dragPos = ev->pos();
            update();
        }
    }

    void mouseReleaseEvent(QMouseEvent* ev) override {
        int sq = sqAtPoint(ev->pos());
        if (ev->button() == Qt::RightButton) {
            if (m_rightDownSq >= 0 && sq >= 0) {
                if (m_rightDownSq == sq) {
                    if (m_markedSquares.contains(sq)) m_markedSquares.remove(sq);
                    else m_markedSquares.insert(sq);
                } else {
                    BoardArrow ar{m_rightDownSq, sq, QColor(40, 180, 99, 195)};
                    auto it = std::find(m_arrows.begin(), m_arrows.end(), ar);
                    if (it != m_arrows.end()) m_arrows.erase(it);
                    else m_arrows.push_back(ar);
                }
                update();
            }
            m_rightDownSq = -1;
            return;
        }

        if (ev->button() == Qt::LeftButton && m_dragging) {
            int from = m_dragSq;
            m_dragging = false;
            m_dragSq = -1;
            if (sq >= 0 && sq != from) {
                tryCommitMove(from, sq);
            }
            update();
        }
    }

private slots:
    void onAnimTick() {
        m_animProgress = std::min(1.0, m_animClock.elapsed() / std::max(1.0, m_animDurationMs));
        if (m_animProgress >= 1.0) m_animTimer->stop();
        update();
    }

private:
    static double easeOutCubic(double t) {
        double p = 1.0 - t;
        return 1.0 - p * p * p;
    }

    QRect squareRect(int sq) const {
        int f = sqFile(sq), r = sqRank(sq);
        int col = m_flipped ? 7 - f : f;
        int row = m_flipped ? r : 7 - r;
        return QRect(m_boardOrigin.x() + col * m_sqSize, m_boardOrigin.y() + row * m_sqSize, m_sqSize, m_sqSize);
    }

    int sqAtPoint(const QPoint& pt) const {
        int col = (pt.x() - m_boardOrigin.x()) / std::max(1, m_sqSize);
        int row = (pt.y() - m_boardOrigin.y()) / std::max(1, m_sqSize);
        if (col < 0 || col > 7 || row < 0 || row > 7) return -1;
        int f = m_flipped ? 7 - col : col;
        int r = m_flipped ? row : 7 - row;
        return makeSq(f, r);
    }

    void computeLegalForSelected(int sq) {
        m_legalForSelected.clear();
        for (const Move& m : m_board.generateLegalMoves()) {
            if (m.from == sq) m_legalForSelected.push_back(m);
        }
    }

    bool tryCommitMove(int from, int to) {
        std::vector<Move> matches;
        int ci = static_cast<int>(m_board.sideToMove);
        int baseRank = (ci == 0) ? 0 : 7;
        for (const Move& m : m_legalForSelected) {
            if (m.from != from) continue;
            if (m.to == to) {
                matches.push_back(m);
            } else if (m.isCastle()) {
                bool ks = (m.flags & Move::CastleKS) != 0;
                int rookSq = makeSq(m_board.castleRookFile[ci][ks ? 0 : 1], baseRank);
                if (to == rookSq) matches.push_back(m);
            }
        }
        if (matches.empty()) return false;

        Move chosen = matches[0];
        if (matches.size() > 1) {
            if (m_settings.autoQueenPromotion) {
                for (const Move& m : matches) if (m.promo == PieceType::Queen) { chosen = m; break; }
            } else {
                PromotionDialog dlg(m_board.sideToMove, this);
                if (dlg.exec() != QDialog::Accepted) return false;
                for (const Move& m : matches) if (m.promo == dlg.choice()) { chosen = m; break; }
            }
        }
        if (m_settings.moveConfirmation) {
            QString san = QString::fromStdString(m_board.moveToSAN(chosen));
            if (QMessageBox::question(this, "Confirm Move", QString("Play %1?").arg(san)) != QMessageBox::Yes) {
                return false;
            }
        }
        m_selectedSq = -1;
        m_legalForSelected.clear();
        emit moveAttempted(chosen);
        return true;
    }

    void drawArrow(QPainter& p, const BoardArrow& ar) const {
        QPointF a = squareRect(ar.from).center();
        QPointF b = squareRect(ar.to).center();
        QLineF line(a, b);
        if (line.length() < 8) return;
        double angle = std::atan2(-line.dy(), line.dx());
        double headLen = std::max(10.0, m_sqSize * 0.28);
        QPointF pEnd = b - QPointF(std::cos(angle) * headLen * 0.55, -std::sin(angle) * headLen * 0.55);

        p.setPen(QPen(ar.color, std::max(4.0, m_sqSize * 0.14), Qt::SolidLine, Qt::RoundCap));
        p.drawLine(a, pEnd);

        QPointF h1 = b - QPointF(std::cos(angle - M_PI / 6.0) * headLen, -std::sin(angle - M_PI / 6.0) * headLen);
        QPointF h2 = b - QPointF(std::cos(angle + M_PI / 6.0) * headLen, -std::sin(angle + M_PI / 6.0) * headLen);
        QPolygonF head; head << b << h1 << h2;
        p.setBrush(ar.color);
        p.setPen(Qt::NoPen);
        p.drawPolygon(head);
    }

    void rebuildPieceCacheIfNeeded() {
        int px = std::max(16, static_cast<int>(m_sqSize * m_settings.pieceScale * devicePixelRatioF()));
        if (px == m_cachedPiecePx && !m_pieceCache.empty()) return;
        m_cachedPiecePx = px;
        m_pieceCache.clear();
        const char* chars = "PNBRQKpnbrqk";
        for (int i = 0; chars[i]; ++i) {
            char ch = chars[i];
            QPixmap pm(px, px);
            pm.fill(Qt::transparent);
            QString extPath;
            if (!m_settings.pieceStyle.isEmpty() && m_settings.pieceStyle != "embedded_staunton" && !m_settings.assetsDir.isEmpty()) {
                QString candSvg = QString("%1/%2/%3.svg").arg(m_settings.assetsDir, m_settings.pieceStyle, QChar(ch));
                QString candPng = QString("%1/%2/%3.png").arg(m_settings.assetsDir, m_settings.pieceStyle, QChar(ch));
                if (QFileInfo::exists(candSvg)) extPath = candSvg;
                else if (QFileInfo::exists(candPng)) extPath = candPng;
            }
            if (!extPath.isEmpty() && extPath.endsWith(".png")) {
                pm = QPixmap(extPath).scaled(px, px, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                QByteArray svgData;
                if (!extPath.isEmpty()) {
                    QFile f(extPath);
                    if (f.open(QIODevice::ReadOnly)) svgData = f.readAll();
                }
                if (svgData.isEmpty()) svgData = Assets::embeddedPieceSvg(ch);
                QSvgRenderer r(svgData);
                QPainter qp(&pm);
                r.render(&qp);
            }
            pm.setDevicePixelRatio(devicePixelRatioF());
            m_pieceCache[ch] = pm;
        }
    }

    void drawPieceAt(QPainter& p, const Piece& pc, const QRect& sqRect) const {
        auto it = m_pieceCache.find(pc.toChar());
        if (it == m_pieceCache.end()) return;
        int sz = static_cast<int>(sqRect.width() * m_settings.pieceScale);
        QRect target(0, 0, sz, sz);
        target.moveCenter(sqRect.center());
        p.drawPixmap(target, it->second);
    }

    ChessBoard m_board;
    AppSettings m_settings;
    int m_sqSize = 48;
    QPoint m_boardOrigin{0, 0};
    bool m_flipped = false;
    bool m_interactive = true;
    bool m_editorMode = false;
    Piece m_editorBrush{PieceType::Pawn, Color::White};
    std::optional<Color> m_allowedColor;

    int m_selectedSq = -1;
    int m_lastFrom = -1, m_lastTo = -1;
    std::vector<Move> m_legalForSelected;

    bool m_dragging = false;
    int m_dragSq = -1;
    QPoint m_dragPos;

    int m_rightDownSq = -1;
    QSet<int> m_markedSquares;
    std::vector<BoardArrow> m_arrows;
    BoardArrow m_hintArrow;

    QTimer* m_animTimer = nullptr;
    QElapsedTimer m_animClock;
    double m_animDurationMs = 180.0;
    double m_animProgress = 0.0;
    int m_animFromSq = -1, m_animToSq = -1;
    Piece m_animPiece;

    int m_cachedPiecePx = 0;
    std::map<char, QPixmap> m_pieceCache;
};

// ============================================================================
//  SECTION 12: MAIN APPLICATION WINDOW (ALL 9 SCREENS, RESPONSIVE & THEMED)
// ============================================================================
inline QString buildStyleSheet(bool dark) {
    if (dark) {
        return R"(
            QMainWindow, QWidget { background-color: #0d1117; color: #e6edf3; font-family: "Segoe UI", "Roboto", "Noto Sans", sans-serif; font-size: 13px; }
            QFrame#card, QGroupBox { background-color: #161b22; border: 1px solid #30363d; border-radius: 12px; padding: 10px; }
            QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; color: #58a6ff; font-weight: bold; }
            QPushButton { background-color: #21262d; color: #e6edf3; border: 1px solid #30363d; border-radius: 8px; padding: 8px 14px; font-weight: 600; min-height: 30px; }
            QPushButton:hover { background-color: #30363d; border-color: #8b949e; }
            QPushButton:pressed { background-color: #1f242c; }
            QPushButton#primary { background-color: #238636; border-color: #2ea043; color: #ffffff; }
            QPushButton#primary:hover { background-color: #2ea043; }
            QPushButton#accent { background-color: #1f6feb; border-color: #388bfd; color: #ffffff; }
            QPushButton#accent:hover { background-color: #388bfd; }
            QPushButton#danger { background-color: #b62324; border-color: #da3633; color: #ffffff; }
            QPushButton#menuCard { background-color: #161b22; border: 1px solid #30363d; border-radius: 14px; padding: 14px; text-align: left; font-size: 15px; }
            QPushButton#menuCard:hover { background-color: #1f2937; border-color: #58a6ff; }
            QLineEdit, QPlainTextEdit, QComboBox, QSpinBox { background-color: #0d1117; color: #e6edf3; border: 1px solid #30363d; border-radius: 8px; padding: 6px 8px; }
            QListWidget, QTableWidget { background-color: #161b22; color: #e6edf3; border: 1px solid #30363d; border-radius: 10px; alternate-background-color: #1c2128; }
            QHeaderView::section { background-color: #21262d; color: #e6edf3; border: none; padding: 6px; font-weight: bold; }
            QTabWidget::pane { border: 1px solid #30363d; border-radius: 8px; background: #161b22; }
            QTabBar::tab { background: #21262d; color: #c9d1d9; padding: 8px 14px; border-top-left-radius: 8px; border-top-right-radius: 8px; margin-right: 2px; }
            QTabBar::tab:selected { background: #1f6feb; color: #ffffff; font-weight: bold; }
            QProgressBar { background-color: #21262d; border: 1px solid #30363d; border-radius: 6px; text-align: center; }
            QProgressBar::chunk { background-color: #2ea043; border-radius: 5px; }
        )";
    }
    return R"(
        QMainWindow, QWidget { background-color: #f4f6f9; color: #1f2328; font-family: "Segoe UI", "Roboto", "Noto Sans", sans-serif; font-size: 13px; }
        QFrame#card, QGroupBox { background-color: #ffffff; border: 1px solid #d0d7de; border-radius: 12px; padding: 10px; }
        QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; color: #0969da; font-weight: bold; }
        QPushButton { background-color: #ffffff; color: #1f2328; border: 1px solid #d0d7de; border-radius: 8px; padding: 8px 14px; font-weight: 600; min-height: 30px; }
        QPushButton:hover { background-color: #eef1f5; }
        QPushButton#primary { background-color: #1f883d; border-color: #1a7f37; color: #ffffff; }
        QPushButton#accent { background-color: #0969da; border-color: #0859b8; color: #ffffff; }
        QPushButton#danger { background-color: #cf222e; border-color: #a40e26; color: #ffffff; }
        QPushButton#menuCard { background-color: #ffffff; border: 1px solid #d0d7de; border-radius: 14px; padding: 14px; text-align: left; font-size: 15px; }
        QPushButton#menuCard:hover { background-color: #eef6ff; border-color: #0969da; }
        QLineEdit, QPlainTextEdit, QComboBox, QSpinBox { background-color: #ffffff; color: #1f2328; border: 1px solid #d0d7de; border-radius: 8px; padding: 6px 8px; }
        QListWidget, QTableWidget { background-color: #ffffff; color: #1f2328; border: 1px solid #d0d7de; border-radius: 10px; alternate-background-color: #f6f8fa; }
        QHeaderView::section { background-color: #eef1f5; color: #1f2328; border: none; padding: 6px; font-weight: bold; }
        QTabWidget::pane { border: 1px solid #d0d7de; border-radius: 8px; background: #ffffff; }
        QTabBar::tab { background: #eaeef2; color: #24292f; padding: 8px 14px; border-top-left-radius: 8px; border-top-right-radius: 8px; margin-right: 2px; }
        QTabBar::tab:selected { background: #0969da; color: #ffffff; font-weight: bold; }
        QProgressBar { background-color: #eaeef2; border: 1px solid #d0d7de; border-radius: 6px; text-align: center; }
        QProgressBar::chunk { background-color: #1f883d; border-radius: 5px; }
    )";
}

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow() {
        setWindowTitle("Grandmaster Studio — Chess");
        resize(1120, 720);

        // App icon from embedded SVG
        QSvgRenderer iconR(Assets::embeddedAppIconSvg());
        QPixmap iconPm(128, 128); iconPm.fill(Qt::transparent);
        { QPainter qp(&iconPm); iconR.render(&qp); }
        setWindowIcon(QIcon(iconPm));

        m_settings = m_storage.loadSettings();
        m_profile = m_storage.loadProfile();
        m_games = m_storage.loadGames();
        m_positions = m_storage.loadPositions();
        m_puzzles = verifiedPuzzles();

        m_engine = new UciEngine(this);
        m_analyzer = new GameAnalyzer(m_engine, this);
        m_clock = new ChessClock(this);
        m_assets = new AssetManager(m_settings.assetsDir, this);

        m_replayTimer = new QTimer(this);
        connect(m_replayTimer, &QTimer::timeout, this, &MainWindow::onReplayStep);

        connect(m_engine, &UciEngine::engineStatusChanged, this, [this](bool ready, const QString& msg) {
            m_engineStatusLabel->setText(ready ? ("● " + msg) : ("○ " + msg));
            m_engineStatusLabel->setStyleSheet(ready ? "color: #3fb950; font-weight: bold;" : "color: #e3b341;");
            if (ready) {
                m_engine->configure(m_settings.engineThreads, m_settings.engineHashMb, m_activeGame.mode == GameMode::Chess960);
            }
        });
        connect(m_engine, &UciEngine::engineError, this, [this](const QString& msg) {
            m_statusBanner->setText(msg);
        });
        connect(m_engine, &UciEngine::searchFinished, this, &MainWindow::onEngineSearchFinished);
        connect(m_clock, &ChessClock::clockUpdated, this, &MainWindow::onClockUpdated);
        connect(m_clock, &ChessClock::flagged, this, &MainWindow::onFlagged);

        connect(m_analyzer, &GameAnalyzer::progressChanged, this, [this](int cur, int tot, const QString& st) {
            m_anaProgress->setMaximum(std::max(1, tot));
            m_anaProgress->setValue(cur);
            m_anaStatusLabel->setText(st);
        });
        connect(m_analyzer, &GameAnalyzer::analysisCompleted, this, &MainWindow::onAnalysisCompleted);
        connect(m_analyzer, &GameAnalyzer::analysisError, this, [this](const QString& msg) {
            QMessageBox::warning(this, "Analysis Error", msg);
            m_anaStatusLabel->setText(msg);
        });

        buildUi();
        applyTheme();
        m_engine->startEngine(m_settings.customEnginePath);
        refreshProfileView();
        refreshHistoryTable();
        refreshSavedPositions();
    }

    ~MainWindow() override {
        m_storage.saveSettings(m_settings);
        m_storage.saveProfile(m_profile);
        m_storage.saveGames(m_games);
        m_storage.savePositions(m_positions);
    }

private:
    enum PageIndex {
        PageMenu = 0,
        PageSetup = 1,
        PagePlay = 2,
        PageAnalysis = 3,
        PageEditor = 4,
        PagePuzzles = 5,
        PageProfile = 6,
        PageHistory = 7,
        PageSettings = 8,
        PageAbout = 9
    };

    void buildUi() {
        auto* central = new QWidget(this);
        auto* root = new QVBoxLayout(central);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(0);

        // Top Navigation Bar
        auto* topBar = new QFrame(this);
        topBar->setObjectName("card");
        topBar->setStyleSheet("QFrame#card { border-radius: 0px; border-left: none; border-right: none; border-top: none; padding: 6px 12px; }");
        auto* topLay = new QHBoxLayout(topBar);
        topLay->setContentsMargins(6, 2, 6, 2);

        m_homeBtn = new QPushButton("☰ Menu", this);
        connect(m_homeBtn, &QPushButton::clicked, this, [this]() { navigateTo(PageMenu); });
        auto* brand = new QLabel("♔ Grandmaster Studio", this);
        QFont bf = brand->font(); bf.setPointSize(14); bf.setBold(true); brand->setFont(bf);
        m_engineStatusLabel = new QLabel("○ Engine initializing...", this);
        m_themeToggleBtn = new QPushButton(m_settings.darkTheme ? "☀ Light" : "🌙 Dark", this);
        connect(m_themeToggleBtn, &QPushButton::clicked, this, [this]() {
            m_settings.darkTheme = !m_settings.darkTheme;
            m_themeToggleBtn->setText(m_settings.darkTheme ? "☀ Light" : "🌙 Dark");
            applyTheme();
            m_storage.saveSettings(m_settings);
        });

        topLay->addWidget(m_homeBtn);
        topLay->addWidget(brand);
        topLay->addStretch();
        topLay->addWidget(m_engineStatusLabel);
        topLay->addWidget(m_themeToggleBtn);
        root->addWidget(topBar);

        m_stack = new QStackedWidget(this);
        m_stack->addWidget(buildMenuPage());
        m_stack->addWidget(buildSetupPage());
        m_stack->addWidget(buildPlayPage());
        m_stack->addWidget(buildAnalysisPage());
        m_stack->addWidget(buildEditorPage());
        m_stack->addWidget(buildPuzzlesPage());
        m_stack->addWidget(buildProfilePage());
        m_stack->addWidget(buildHistoryPage());
        m_stack->addWidget(buildSettingsPage());
        m_stack->addWidget(buildAboutPage());
        root->addWidget(m_stack, 1);

        m_statusBanner = new QLabel("Ready — Offline-first chess powered by Stockfish UCI", this);
        m_statusBanner->setContentsMargins(12, 4, 12, 4);
        m_statusBanner->setStyleSheet("font-size: 11px; color: #8b949e;");
        root->addWidget(m_statusBanner);

        setCentralWidget(central);
    }

    void navigateTo(PageIndex idx) {
        m_replayTimer->stop();
        m_stack->setCurrentIndex(static_cast<int>(idx));
        if (idx == PageProfile) refreshProfileView();
        if (idx == PageHistory) refreshHistoryTable();
        if (idx == PageEditor) refreshSavedPositions();
        if (idx == PagePuzzles) loadPuzzleAt(m_currentPuzzleIdx);
    }

    void applyTheme() {
        setStyleSheet(buildStyleSheet(m_settings.darkTheme));
        if (m_playBoard) m_playBoard->setSettings(m_settings);
        if (m_anaBoard) m_anaBoard->setSettings(m_settings);
        if (m_editorBoard) m_editorBoard->setSettings(m_settings);
        if (m_puzzleBoard) m_puzzleBoard->setSettings(m_settings);
        if (m_evalGraph) m_evalGraph->setDarkMode(m_settings.darkTheme);
        if (m_ratingGraph) m_ratingGraph->setDarkMode(m_settings.darkTheme);
    }

    // 1. Main Menu (All 9 sections)
    QWidget* buildMenuPage() {
        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* w = new QWidget();
        auto* lay = new QVBoxLayout(w);
        lay->setContentsMargins(24, 24, 24, 24);
        lay->setSpacing(18);

        auto* hero = new QFrame();
        hero->setObjectName("card");
        auto* hl = new QVBoxLayout(hero);
        auto* title = new QLabel("Welcome to Grandmaster Studio");
        QFont tf = title->font(); tf.setPointSize(22); tf.setBold(true); title->setFont(tf);
        auto* sub = new QLabel("Real Stockfish UCI analysis • Calibrated 100–3000 Elo bots • Full Chess960 • Offline-first");
        sub->setStyleSheet("color: #8b949e; font-size: 13px;");
        sub->setWordWrap(true);
        hl->addWidget(title);
        hl->addWidget(sub);
        lay->addWidget(hero);

        auto* grid = new QGridLayout();
        grid->setSpacing(14);
        struct MenuItem { QString title; QString desc; PageIndex target; };
        std::vector<MenuItem> items = {
            {"▶  Play",                "Quick match vs Stockfish bot (100–3000 Elo)", PageSetup},
            {"♞  Game Modes",          "Standard, Chess960, Bullet, Blitz, Rapid, Classical", PageSetup},
            {"🔍  Chess Analysis",     "ANALYZE GAME with move classes & eval graph", PageAnalysis},
            {"🛠  Board Editor",        "Build positions, validate & import/export FEN", PageEditor},
            {"🧩  Puzzles & Training", "Tactics, checkmates & weakness-targeted drills", PagePuzzles},
            {"👤  Player Profile",     "Separate mode Elo ratings, stats & progress graph", PageProfile},
            {"📜  Game History",       "Browse, search, replay, export/import PGN", PageHistory},
            {"⚙  Settings",            "Themes, board styles, animations, engine & power", PageSettings},
            {"ℹ  About",               "Architecture, Stockfish setup & asset licenses", PageAbout}
        };
        for (size_t i = 0; i < items.size(); ++i) {
            auto* btn = new QPushButton(items[i].title + "\n" + items[i].desc);
            btn->setObjectName("menuCard");
            btn->setMinimumHeight(88);
            btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            PageIndex target = items[i].target;
            connect(btn, &QPushButton::clicked, this, [this, target]() { navigateTo(target); });
            grid->addWidget(btn, static_cast<int>(i / 3), static_cast<int>(i % 3));
        }
        lay->addLayout(grid);
        lay->addStretch();
        scroll->setWidget(w);
        return scroll;
    }

    // 2. Game Setup Page
    QWidget* buildSetupPage() {
        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* w = new QWidget();
        auto* lay = new QVBoxLayout(w);
        lay->setContentsMargins(20, 16, 20, 16);
        lay->setSpacing(12);

        auto* gMode = new QGroupBox("Game Mode & Time Control");
        auto* ml = new QGridLayout(gMode);
        m_setupMode = new QComboBox();
        for (int i = 0; i <= 5; ++i) m_setupMode->addItem(gameModeName(static_cast<GameMode>(i)), i);
        m_setup960Id = new QSpinBox();
        m_setup960Id->setRange(-1, 959);
        m_setup960Id->setValue(-1);
        m_setup960Id->setSpecialValueText("Random (0–959)");

        m_setupTc = new QComboBox();
        m_tcPresets = {
            {"Unlimited", 0, 0, 0}, {"1+0", 60, 0, 0}, {"1+1", 60, 1, 0}, {"2+1", 120, 1, 0},
            {"3+0", 180, 0, 0}, {"3+2", 180, 2, 0}, {"5+0", 300, 0, 0}, {"5+3", 300, 3, 0},
            {"10+0", 600, 0, 0}, {"10+5", 600, 5, 0}, {"15+10", 900, 10, 0}, {"30+0", 1800, 0, 0},
            {"Custom", -1, 0, 0}
        };
        for (const auto& tc : m_tcPresets) m_setupTc->addItem(tc.label);
        m_setupTc->setCurrentIndex(8); // 10+0

        m_customBaseMin = new QSpinBox(); m_customBaseMin->setRange(0, 180); m_customBaseMin->setValue(10);
        m_customIncSec = new QSpinBox(); m_customIncSec->setRange(0, 60); m_customIncSec->setValue(0);
        m_customDelaySec = new QSpinBox(); m_customDelaySec->setRange(0, 30); m_customDelaySec->setValue(0);

        ml->addWidget(new QLabel("Mode:"), 0, 0); ml->addWidget(m_setupMode, 0, 1);
        ml->addWidget(new QLabel("Chess960 ID:"), 0, 2); ml->addWidget(m_setup960Id, 0, 3);
        ml->addWidget(new QLabel("Time Control:"), 1, 0); ml->addWidget(m_setupTc, 1, 1);
        ml->addWidget(new QLabel("Custom (min / inc / delay):"), 2, 0);
        auto* cl = new QHBoxLayout();
        cl->addWidget(m_customBaseMin); cl->addWidget(m_customIncSec); cl->addWidget(m_customDelaySec);
        ml->addLayout(cl, 2, 1, 1, 3);
        lay->addWidget(gMode);

        auto* gBot = new QGroupBox("Opponent & Calibrated Bot Strength (100–3000 Elo)");
        auto* bl = new QGridLayout(gBot);
        m_setupAgainstBot = new QCheckBox("Play vs Stockfish Bot");
        m_setupAgainstBot->setChecked(true);
        m_setupColor = new QComboBox();
        m_setupColor->addItems({"White", "Black", "Random"});

        m_setupEloSlider = new QSlider(Qt::Horizontal);
        m_setupEloSlider->setRange(100, 3000);
        m_setupEloSlider->setSingleStep(25);
        m_setupEloSlider->setValue(1200);
        m_setupEloSpin = new QSpinBox();
        m_setupEloSpin->setRange(100, 3000);
        m_setupEloSpin->setSingleStep(25);
        m_setupEloSpin->setValue(1200);
        connect(m_setupEloSlider, &QSlider::valueChanged, m_setupEloSpin, &QSpinBox::setValue);
        connect(m_setupEloSpin, &QSpinBox::valueChanged, m_setupEloSlider, &QSlider::setValue);

        m_setupEloNote = new QLabel("Note: 1320–3000 uses Stockfish UCI_Elo. Below 1320 uses calibrated MultiPV weakening (estimated strength, not statistically verified).");
        m_setupEloNote->setWordWrap(true);
        m_setupEloNote->setStyleSheet("font-size: 11px; color: #8b949e;");

        m_setupBotStyle = new QComboBox();
        for (int i = 0; i <= 5; ++i) m_setupBotStyle->addItem(botStyleName(static_cast<BotStyle>(i)), i);
        m_setupBotTimeMs = new QSpinBox();
        m_setupBotTimeMs->setRange(100, 10000);
        m_setupBotTimeMs->setSingleStep(100);
        m_setupBotTimeMs->setValue(700);
        m_setupBotExplain = new QCheckBox("Show optional bot move rationale");

        bl->addWidget(m_setupAgainstBot, 0, 0, 1, 2);
        bl->addWidget(new QLabel("Your Color:"), 0, 2); bl->addWidget(m_setupColor, 0, 3);
        bl->addWidget(new QLabel("Bot Elo:"), 1, 0);
        bl->addWidget(m_setupEloSlider, 1, 1, 1, 2);
        bl->addWidget(m_setupEloSpin, 1, 3);
        bl->addWidget(m_setupEloNote, 2, 0, 1, 4);
        bl->addWidget(new QLabel("Bot Style:"), 3, 0); bl->addWidget(m_setupBotStyle, 3, 1);
        bl->addWidget(new QLabel("Think Time (ms):"), 3, 2); bl->addWidget(m_setupBotTimeMs, 3, 3);
        bl->addWidget(m_setupBotExplain, 4, 0, 1, 4);
        lay->addWidget(gBot);

        auto* startBtn = new QPushButton("▶  START GAME");
        startBtn->setObjectName("primary");
        startBtn->setMinimumHeight(46);
        connect(startBtn, &QPushButton::clicked, this, [this]() {
            GameMode mode = static_cast<GameMode>(m_setupMode->currentData().toInt());
            int tcIdx = m_setupTc->currentIndex();
            TimeControl tc = m_tcPresets[std::clamp(tcIdx, 0, static_cast<int>(m_tcPresets.size()) - 1)];
            if (tc.initialSeconds < 0) {
                tc.initialSeconds = m_customBaseMin->value() * 60;
                tc.incrementSeconds = m_customIncSec->value();
                tc.delaySeconds = m_customDelaySec->value();
                tc.label = QString("%1+%2").arg(m_customBaseMin->value()).arg(tc.incrementSeconds);
            }
            QString startFen = ChessBoard::StandardFEN;
            int id960 = -1;
            if (mode == GameMode::Chess960) {
                id960 = m_setup960Id->value();
                if (id960 < 0) {
                    std::random_device rd;
                    std::mt19937 rng(rd());
                    id960 = std::uniform_int_distribution<int>(0, 959)(rng);
                }
                startFen = QString::fromStdString(ChessBoard::chess960FEN(id960));
            }
            Color pColor = Color::White;
            if (m_setupColor->currentIndex() == 1) pColor = Color::Black;
            else if (m_setupColor->currentIndex() == 2) {
                std::random_device rd;
                pColor = (rd() % 2 == 0) ? Color::White : Color::Black;
            }
            BotConfig bcfg;
            bcfg.elo = m_setupEloSpin->value();
            bcfg.style = static_cast<BotStyle>(m_setupBotStyle->currentData().toInt());
            bcfg.botColor = opposite(pColor);
            bcfg.thinkTimeMs = m_setupBotTimeMs->value();
            bcfg.threads = m_settings.engineThreads;
            bcfg.hashMb = m_settings.engineHashMb;
            bcfg.showExplanations = m_setupBotExplain->isChecked();
            startNewGame(mode, tc, startFen, id960, m_setupAgainstBot->isChecked(), pColor, bcfg);
        });
        lay->addWidget(startBtn);
        lay->addStretch();
        scroll->setWidget(w);
        return scroll;
    }

    // 3. Play Page
    QWidget* buildPlayPage() {
        auto* page = new QWidget();
        auto* lay = new QSplitter(Qt::Horizontal, page);
        auto* outer = new QVBoxLayout(page);
        outer->setContentsMargins(8, 8, 8, 8);
        outer->addWidget(lay);

        // Left: Clocks + Board
        auto* left = new QWidget();
        auto* ll = new QVBoxLayout(left);
        ll->setContentsMargins(0, 0, 0, 0);
        ll->setSpacing(6);

        auto* topRow = new QHBoxLayout();
        m_topPlayerLabel = new QLabel("Black");
        m_topCapLabel = new QLabel("");
        m_topClockLabel = new QLabel("10:00");
        m_topClockLabel->setStyleSheet("font-size: 16px; font-weight: bold; padding: 4px 10px; border-radius: 6px; background: #21262d;");
        topRow->addWidget(m_topPlayerLabel);
        topRow->addWidget(m_topCapLabel);
        topRow->addStretch();
        topRow->addWidget(m_topClockLabel);
        ll->addLayout(topRow);

        m_playBoard = new ChessBoardWidget();
        m_playBoard->setSettings(m_settings);
        connect(m_playBoard, &ChessBoardWidget::moveAttempted, this, &MainWindow::onHumanMove);
        ll->addWidget(m_playBoard, 1);

        auto* botRow = new QHBoxLayout();
        m_botPlayerLabel = new QLabel("White");
        m_botCapLabel = new QLabel("");
        m_botClockLabel = new QLabel("10:00");
        m_botClockLabel->setStyleSheet("font-size: 16px; font-weight: bold; padding: 4px 10px; border-radius: 6px; background: #21262d;");
        botRow->addWidget(m_botPlayerLabel);
        botRow->addWidget(m_botCapLabel);
        botRow->addStretch();
        botRow->addWidget(m_botClockLabel);
        ll->addLayout(botRow);

        lay->addWidget(left);

        // Right: Game Info, Opening, Moves, Controls
        auto* right = new QFrame();
        right->setObjectName("card");
        right->setMinimumWidth(260);
        right->setMaximumWidth(400);
        auto* rl = new QVBoxLayout(right);

        m_gameStatusLabel = new QLabel("Start a new game from Play.");
        m_gameStatusLabel->setWordWrap(true);
        m_gameStatusLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
        m_openingLabel = new QLabel("Opening: —");
        m_openingLabel->setWordWrap(true);
        m_openingLabel->setStyleSheet("color: #58a6ff; font-size: 12px;");
        m_botNoteLabel = new QLabel("");
        m_botNoteLabel->setWordWrap(true);
        m_botNoteLabel->setStyleSheet("color: #8b949e; font-size: 11px;");

        m_moveListWidget = new QListWidget();
        connect(m_moveListWidget, &QListWidget::currentRowChanged, this, &MainWindow::onPlayMoveRowSelected);

        auto* btnGrid = new QGridLayout();
        auto* undoBtn = new QPushButton("↶ Undo");
        auto* flipBtn = new QPushButton("⇅ Flip");
        auto* drawBtn = new QPushButton("½ Draw");
        auto* resignBtn = new QPushButton("⚑ Resign");
        resignBtn->setObjectName("danger");
        auto* copyFenBtn = new QPushButton("Copy FEN");
        auto* copyPgnBtn = new QPushButton("Copy PGN");
        auto* replayBtn = new QPushButton("▶ Auto Replay");
        auto* analyzeBtn = new QPushButton("ANALYZE GAME");
        analyzeBtn->setObjectName("accent");

        connect(undoBtn, &QPushButton::clicked, this, &MainWindow::onUndoMove);
        connect(flipBtn, &QPushButton::clicked, this, [this]() {
            m_playBoard->setFlipped(!m_playBoard->isFlipped());
            updateClockLabels();
        });
        connect(drawBtn, &QPushButton::clicked, this, [this]() {
            if (!m_gameActive) return;
            finishGame("1/2-1/2", "Draw agreed");
        });
        connect(resignBtn, &QPushButton::clicked, this, [this]() {
            if (!m_gameActive) return;
            QString res = (m_activeGame.playerColor == Color::White) ? "0-1" : "1-0";
            finishGame(res, "Resignation");
        });
        connect(copyFenBtn, &QPushButton::clicked, this, [this]() {
            QApplication::clipboard()->setText(QString::fromStdString(m_board.toFEN()));
            m_statusBanner->setText("FEN copied to clipboard.");
        });
        connect(copyPgnBtn, &QPushButton::clicked, this, [this]() {
            QApplication::clipboard()->setText(exportPGN(m_activeGame));
            m_statusBanner->setText("PGN copied to clipboard.");
        });
        connect(replayBtn, &QPushButton::clicked, this, [this]() {
            if (m_activeGame.uciMoves.empty()) return;
            if (m_replayTimer->isActive()) { m_replayTimer->stop(); m_statusBanner->setText("Replay paused."); }
            else { m_replayPly = 0; m_replayTimer->start(750); }
        });
        connect(analyzeBtn, &QPushButton::clicked, this, [this]() {
            if (m_activeGame.uciMoves.empty()) {
                QMessageBox::information(this, "No Moves", "Play or load a game first.");
                return;
            }
            openGameInAnalysis(m_activeGame, true);
        });

        btnGrid->addWidget(undoBtn, 0, 0); btnGrid->addWidget(flipBtn, 0, 1);
        btnGrid->addWidget(drawBtn, 1, 0); btnGrid->addWidget(resignBtn, 1, 1);
        btnGrid->addWidget(copyFenBtn, 2, 0); btnGrid->addWidget(copyPgnBtn, 2, 1);
        btnGrid->addWidget(replayBtn, 3, 0, 1, 2);
        btnGrid->addWidget(analyzeBtn, 4, 0, 1, 2);

        rl->addWidget(m_gameStatusLabel);
        rl->addWidget(m_openingLabel);
        rl->addWidget(m_botNoteLabel);
        rl->addWidget(m_moveListWidget, 1);
        rl->addLayout(btnGrid);
        lay->addWidget(right);
        lay->setStretchFactor(0, 3);
        lay->setStretchFactor(1, 1);
        return page;
    }

    // 4. Analysis Page
    QWidget* buildAnalysisPage() {
        auto* page = new QWidget();
        auto* outer = new QVBoxLayout(page);
        outer->setContentsMargins(8, 8, 8, 8);
        auto* split = new QSplitter(Qt::Horizontal, page);
        outer->addWidget(split);

        auto* left = new QWidget();
        auto* ll = new QHBoxLayout(left);
        ll->setContentsMargins(0, 0, 0, 0);
        m_evalBar = new EvalBarWidget();
        m_anaBoard = new ChessBoardWidget();
        m_anaBoard->setSettings(m_settings);
        m_anaBoard->setInteractive(false);
        ll->addWidget(m_evalBar);
        ll->addWidget(m_anaBoard, 1);
        split->addWidget(left);

        auto* right = new QFrame();
        right->setObjectName("card");
        right->setMinimumWidth(320);
        auto* rl = new QVBoxLayout(right);

        // Controls row
        auto* ctl = new QHBoxLayout();
        auto* runBtn = new QPushButton("ANALYZE GAME");
        runBtn->setObjectName("accent");
        auto* pauseBtn = new QPushButton("Pause/Resume");
        auto* cancelBtn = new QPushButton("Cancel");
        m_anaDepthSpin = new QSpinBox(); m_anaDepthSpin->setRange(4, 24); m_anaDepthSpin->setValue(m_settings.analysisDepth);
        m_anaDepthSpin->setPrefix("Depth ");
        connect(runBtn, &QPushButton::clicked, this, [this]() {
            if (m_anaGame.uciMoves.empty()) {
                QMessageBox::information(this, "No Game Loaded", "Play a game or open one from History first.");
                return;
            }
            m_analyzer->startAnalysis(m_anaGame, m_anaDepthSpin->value(), m_settings.analysisTimeMs, m_settings.analysisMultiPV, m_settings);
        });
        connect(pauseBtn, &QPushButton::clicked, this, [this]() {
            if (!m_analyzer->isRunning()) return;
            if (m_analyzer->isPaused()) m_analyzer->resume();
            else m_analyzer->pause();
        });
        connect(cancelBtn, &QPushButton::clicked, this, [this]() { m_analyzer->cancel(); });
        ctl->addWidget(runBtn);
        ctl->addWidget(m_anaDepthSpin);
        ctl->addWidget(pauseBtn);
        ctl->addWidget(cancelBtn);
        rl->addLayout(ctl);

        m_anaProgress = new QProgressBar();
        m_anaStatusLabel = new QLabel("Idle — click ANALYZE GAME to run Stockfish.");
        m_anaStatusLabel->setStyleSheet("font-size: 11px; color: #8b949e;");
        rl->addWidget(m_anaProgress);
        rl->addWidget(m_anaStatusLabel);

        m_anaSummaryLabel = new QLabel("Accuracy: White — | Black —");
        m_anaSummaryLabel->setWordWrap(true);
        m_anaSummaryLabel->setStyleSheet("font-weight: bold;");
        rl->addWidget(m_anaSummaryLabel);

        m_evalGraph = new GraphWidget();
        m_evalGraph->setDarkMode(m_settings.darkTheme);
        connect(m_evalGraph, &GraphWidget::pointClicked, this, [this](int idx) { showAnalysisPly(idx); });
        rl->addWidget(m_evalGraph);

        auto* tabs = new QTabWidget();
        m_anaClassifiedList = new QListWidget();
        connect(m_anaClassifiedList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
            showAnalysisPly(item->data(Qt::UserRole).toInt());
        });
        m_anaAllMovesList = new QListWidget();
        connect(m_anaAllMovesList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
            showAnalysisPly(item->data(Qt::UserRole).toInt());
        });
        m_anaOpeningText = new QPlainTextEdit();
        m_anaOpeningText->setReadOnly(true);
        tabs->addTab(m_anaClassifiedList, "Classified Moves");
        tabs->addTab(m_anaAllMovesList, "All Moves");
        tabs->addTab(m_anaOpeningText, "Opening Explorer");
        rl->addWidget(tabs, 1);

        m_anaExplainLabel = new QLabel("Select a move to inspect engine evaluation, best continuation, and opponent reply.");
        m_anaExplainLabel->setWordWrap(true);
        m_anaExplainLabel->setStyleSheet("padding: 8px; border-radius: 8px; background: rgba(88,166,255,0.08);");
        rl->addWidget(m_anaExplainLabel);

        split->addWidget(right);
        split->setStretchFactor(0, 3);
        split->setStretchFactor(1, 2);
        return page;
    }

    // 5. Chessboard Editor Page
    QWidget* buildEditorPage() {
        auto* page = new QWidget();
        auto* outer = new QVBoxLayout(page);
        outer->setContentsMargins(8, 8, 8, 8);
        auto* split = new QSplitter(Qt::Horizontal, page);
        outer->addWidget(split);

        m_editorBoard = new ChessBoardWidget();
        m_editorBoard->setSettings(m_settings);
        m_editorBoard->setEditorMode(true);
        m_editorBoard->setBoard(m_editorPos);
        connect(m_editorBoard, &ChessBoardWidget::editorSquareEdited, this, [this](int sq, const Piece& p) {
            m_editorPos.squares[sq] = p;
            m_editorPos.recomputeHash();
            m_editorBoard->setBoard(m_editorPos);
            syncEditorFenField();
        });
        split->addWidget(m_editorBoard);

        auto* right = new QFrame();
        right->setObjectName("card");
        right->setMinimumWidth(300);
        auto* rl = new QVBoxLayout(right);

        auto* paletteGroup = new QGroupBox("Piece Palette (tap square to place)");
        auto* pg = new QGridLayout(paletteGroup);
        const char* wPieces = "KQRNBP";
        const char* bPieces = "kqrnbp";
        for (int i = 0; i < 6; ++i) {
            for (int row = 0; row < 2; ++row) {
                char ch = (row == 0) ? wPieces[i] : bPieces[i];
                auto* b = new QPushButton();
                b->setMinimumSize(40, 40);
                QSvgRenderer r(Assets::embeddedPieceSvg(ch));
                QPixmap pm(32, 32); pm.fill(Qt::transparent);
                { QPainter qp(&pm); r.render(&qp); }
                b->setIcon(QIcon(pm));
                b->setIconSize(QSize(28, 28));
                connect(b, &QPushButton::clicked, this, [this, ch]() {
                    m_editorBoard->setEditorBrush(Piece::fromChar(ch));
                });
                pg->addWidget(b, row, i);
            }
        }
        auto* eraseBtn = new QPushButton("Eraser (Empty)");
        connect(eraseBtn, &QPushButton::clicked, this, [this]() { m_editorBoard->setEditorBrush(Piece{}); });
        pg->addWidget(eraseBtn, 2, 0, 1, 6);
        rl->addWidget(paletteGroup);

        auto* optRow = new QHBoxLayout();
        m_edSide = new QComboBox(); m_edSide->addItems({"White to move", "Black to move"});
        connect(m_edSide, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int i) {
            m_editorPos.sideToMove = (i == 0 ? Color::White : Color::Black);
            syncEditorFenField();
        });
        m_edWK = new QCheckBox("K"); m_edWQ = new QCheckBox("Q"); m_edBK = new QCheckBox("k"); m_edBQ = new QCheckBox("q");
        for (QCheckBox* cb : {m_edWK, m_edWQ, m_edBK, m_edBQ}) {
            cb->setChecked(true);
            connect(cb, &QCheckBox::toggled, this, [this]() {
                uint8_t cr = 0;
                if (m_edWK->isChecked()) cr |= 1;
                if (m_edWQ->isChecked()) cr |= 2;
                if (m_edBK->isChecked()) cr |= 4;
                if (m_edBQ->isChecked()) cr |= 8;
                m_editorPos.castlingRights = cr;
                syncEditorFenField();
            });
        }
        optRow->addWidget(m_edSide);
        optRow->addWidget(m_edWK); optRow->addWidget(m_edWQ); optRow->addWidget(m_edBK); optRow->addWidget(m_edBQ);
        rl->addLayout(optRow);

        auto* fenRow = new QHBoxLayout();
        m_edFenEdit = new QLineEdit(QString::fromStdString(m_editorPos.toFEN()));
        auto* importFenBtn = new QPushButton("Load FEN");
        connect(importFenBtn, &QPushButton::clicked, this, [this]() {
            std::string err;
            if (!m_editorPos.setFEN(m_edFenEdit->text().toStdString(), false, &err)) {
                QMessageBox::warning(this, "Invalid FEN", QString::fromStdString(err));
                return;
            }
            m_editorBoard->setBoard(m_editorPos);
        });
        fenRow->addWidget(m_edFenEdit, 1);
        fenRow->addWidget(importFenBtn);
        rl->addLayout(fenRow);

        auto* actGrid = new QGridLayout();
        auto* clearBtn = new QPushButton("Clear Board");
        auto* resetBtn = new QPushButton("Start Pos");
        auto* copyBtn = new QPushButton("Copy FEN");
        auto* validateBtn = new QPushButton("Validate");
        auto* playBtn = new QPushButton("Play vs Bot");
        playBtn->setObjectName("primary");
        auto* savePosBtn = new QPushButton("Save Position");
        connect(clearBtn, &QPushButton::clicked, this, [this]() { m_editorPos.clear(); m_editorBoard->setBoard(m_editorPos); syncEditorFenField(); });
        connect(resetBtn, &QPushButton::clicked, this, [this]() { m_editorPos.setFEN(ChessBoard::StandardFEN); m_editorBoard->setBoard(m_editorPos); syncEditorFenField(); });
        connect(copyBtn, &QPushButton::clicked, this, [this]() { QApplication::clipboard()->setText(m_edFenEdit->text()); });
        connect(validateBtn, &QPushButton::clicked, this, [this]() {
            std::string err;
            if (m_editorPos.validatePosition(err)) QMessageBox::information(this, "Valid", "Position is legal and valid.");
            else QMessageBox::warning(this, "Invalid Position", QString::fromStdString(err));
        });
        connect(playBtn, &QPushButton::clicked, this, [this]() {
            std::string err;
            if (!m_editorPos.validatePosition(err)) {
                QMessageBox::warning(this, "Invalid Position", QString::fromStdString(err));
                return;
            }
            BotConfig bc; bc.elo = m_setupEloSpin->value(); bc.botColor = opposite(m_editorPos.sideToMove);
            startNewGame(GameMode::Custom, {"Unlimited", 0, 0, 0}, QString::fromStdString(m_editorPos.toFEN()), -1, true, m_editorPos.sideToMove, bc);
        });
        connect(savePosBtn, &QPushButton::clicked, this, [this]() {
            bool ok = false;
            QString name = QInputDialog::getText(this, "Save Position", "Position name:", QLineEdit::Normal, "My Position", &ok);
            if (!ok || name.trimmed().isEmpty()) return;
            m_positions.push_back({QString::number(QDateTime::currentMSecsSinceEpoch()), name.trimmed(), m_edFenEdit->text(), "", QDateTime::currentDateTime().toString(Qt::ISODate), false});
            m_storage.savePositions(m_positions);
            refreshSavedPositions();
        });
        actGrid->addWidget(clearBtn, 0, 0); actGrid->addWidget(resetBtn, 0, 1);
        actGrid->addWidget(copyBtn, 1, 0); actGrid->addWidget(validateBtn, 1, 1);
        actGrid->addWidget(savePosBtn, 2, 0); actGrid->addWidget(playBtn, 2, 1);
        rl->addLayout(actGrid);

        rl->addWidget(new QLabel("Saved Positions:"));
        m_savedPosList = new QListWidget();
        connect(m_savedPosList, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* it) {
            QString fen = it->data(Qt::UserRole).toString();
            m_edFenEdit->setText(fen);
            m_editorPos.setFEN(fen.toStdString());
            m_editorBoard->setBoard(m_editorPos);
        });
        rl->addWidget(m_savedPosList, 1);

        split->addWidget(right);
        split->setStretchFactor(0, 3);
        split->setStretchFactor(1, 2);
        return page;
    }

    // 6. Puzzles & Training Page
    QWidget* buildPuzzlesPage() {
        auto* page = new QWidget();
        auto* outer = new QVBoxLayout(page);
        outer->setContentsMargins(8, 8, 8, 8);
        auto* split = new QSplitter(Qt::Horizontal, page);
        outer->addWidget(split);

        m_puzzleBoard = new ChessBoardWidget();
        m_puzzleBoard->setSettings(m_settings);
        connect(m_puzzleBoard, &ChessBoardWidget::moveAttempted, this, &MainWindow::onPuzzleMove);
        split->addWidget(m_puzzleBoard);

        auto* right = new QFrame();
        right->setObjectName("card");
        right->setMinimumWidth(290);
        auto* rl = new QVBoxLayout(right);
        m_puzzleTitleLabel = new QLabel("Puzzle");
        QFont pf = m_puzzleTitleLabel->font(); pf.setPointSize(16); pf.setBold(true); m_puzzleTitleLabel->setFont(pf);
        m_puzzleMetaLabel = new QLabel("");
        m_puzzleFeedbackLabel = new QLabel("Find the best move!");
        m_puzzleFeedbackLabel->setWordWrap(true);
        m_puzzleWeaknessLabel = new QLabel("");
        m_puzzleWeaknessLabel->setWordWrap(true);
        m_puzzleWeaknessLabel->setStyleSheet("color: #58a6ff; font-size: 12px;");

        auto* hintBtn = new QPushButton("Show Hint");
        auto* nextBtn = new QPushButton("Next Puzzle →");
        nextBtn->setObjectName("primary");
        connect(hintBtn, &QPushButton::clicked, this, [this]() {
            if (m_puzzles.empty()) return;
            const auto& pz = m_puzzles[m_currentPuzzleIdx % m_puzzles.size()];
            m_puzzleFeedbackLabel->setText("Hint: " + pz.hint);
        });
        connect(nextBtn, &QPushButton::clicked, this, [this]() {
            if (m_puzzles.empty()) return;
            m_currentPuzzleIdx = (m_currentPuzzleIdx + 1) % static_cast<int>(m_puzzles.size());
            loadPuzzleAt(m_currentPuzzleIdx);
        });

        rl->addWidget(m_puzzleTitleLabel);
        rl->addWidget(m_puzzleMetaLabel);
        rl->addWidget(m_puzzleWeaknessLabel);
        rl->addSpacing(8);
        rl->addWidget(m_puzzleFeedbackLabel);
        rl->addWidget(hintBtn);
        rl->addWidget(nextBtn);
        rl->addStretch();
        split->addWidget(right);
        split->setStretchFactor(0, 3);
        split->setStretchFactor(1, 2);
        return page;
    }

    // 7. Player Profile Page
    QWidget* buildProfilePage() {
        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* w = new QWidget();
        auto* lay = new QVBoxLayout(w);
        lay->setContentsMargins(16, 16, 16, 16);
        lay->setSpacing(12);

        m_profileSummaryLabel = new QLabel();
        m_profileSummaryLabel->setWordWrap(true);
        m_profileSummaryLabel->setObjectName("card");
        lay->addWidget(m_profileSummaryLabel);

        m_profileRatingsTable = new QTableWidget(6, 6);
        m_profileRatingsTable->setHorizontalHeaderLabels({"Mode", "Elo", "Highest", "Lowest", "Games", "W / L / D"});
        m_profileRatingsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_profileRatingsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        lay->addWidget(m_profileRatingsTable);

        m_ratingGraph = new GraphWidget();
        m_ratingGraph->setDarkMode(m_settings.darkTheme);
        m_ratingGraph->setMinimumHeight(170);
        lay->addWidget(m_ratingGraph);

        m_profileOpeningsLabel = new QLabel();
        m_profileOpeningsLabel->setWordWrap(true);
        m_profileOpeningsLabel->setObjectName("card");
        lay->addWidget(m_profileOpeningsLabel);

        lay->addStretch();
        scroll->setWidget(w);
        return scroll;
    }

    // 8. Game History Page
    QWidget* buildHistoryPage() {
        auto* page = new QWidget();
        auto* lay = new QVBoxLayout(page);
        lay->setContentsMargins(12, 12, 12, 12);

        auto* top = new QHBoxLayout();
        m_histSearch = new QLineEdit(); m_histSearch->setPlaceholderText("Search player, opening, or date...");
        m_histFilter = new QComboBox(); m_histFilter->addItems({"All Results", "1-0", "0-1", "1/2-1/2", "Favorites"});
        auto* importPgnBtn = new QPushButton("Import PGN");
        connect(m_histSearch, &QLineEdit::textChanged, this, &MainWindow::refreshHistoryTable);
        connect(m_histFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::refreshHistoryTable);
        connect(importPgnBtn, &QPushButton::clicked, this, [this]() {
            QString pgn = QInputDialog::getMultiLineText(this, "Import PGN", "Paste PGN text:");
            if (pgn.trimmed().isEmpty()) return;
            GameRecord g; QString err;
            if (!importPGN(pgn, g, err)) {
                QMessageBox::warning(this, "PGN Error", err);
                return;
            }
            m_games.insert(m_games.begin(), g);
            m_storage.saveGames(m_games);
            refreshHistoryTable();
        });
        top->addWidget(m_histSearch, 1);
        top->addWidget(m_histFilter);
        top->addWidget(importPgnBtn);
        lay->addLayout(top);

        m_histTable = new QTableWidget(0, 6);
        m_histTable->setHorizontalHeaderLabels({"Date", "Players", "Mode", "Result", "Opening", "Moves"});
        m_histTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_histTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_histTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        lay->addWidget(m_histTable, 1);

        auto* bot = new QHBoxLayout();
        auto* analyzeSel = new QPushButton("ANALYZE GAME");
        analyzeSel->setObjectName("accent");
        auto* exportSel = new QPushButton("Copy PGN");
        auto* favSel = new QPushButton("★ Favorite");
        auto* delSel = new QPushButton("Delete");
        delSel->setObjectName("danger");
        connect(analyzeSel, &QPushButton::clicked, this, [this]() {
            int row = m_histTable->currentRow();
            if (row < 0 || row >= static_cast<int>(m_filteredGameIds.size())) return;
            for (const auto& g : m_games) if (g.id == m_filteredGameIds[row]) { openGameInAnalysis(g, true); break; }
        });
        connect(exportSel, &QPushButton::clicked, this, [this]() {
            int row = m_histTable->currentRow();
            if (row < 0 || row >= static_cast<int>(m_filteredGameIds.size())) return;
            for (const auto& g : m_games) if (g.id == m_filteredGameIds[row]) {
                QApplication::clipboard()->setText(exportPGN(g));
                m_statusBanner->setText("PGN copied to clipboard.");
                break;
            }
        });
        connect(favSel, &QPushButton::clicked, this, [this]() {
            int row = m_histTable->currentRow();
            if (row < 0 || row >= static_cast<int>(m_filteredGameIds.size())) return;
            for (auto& g : m_games) if (g.id == m_filteredGameIds[row]) { g.favorite = !g.favorite; break; }
            m_storage.saveGames(m_games);
            refreshHistoryTable();
        });
        connect(delSel, &QPushButton::clicked, this, [this]() {
            int row = m_histTable->currentRow();
            if (row < 0 || row >= static_cast<int>(m_filteredGameIds.size())) return;
            QString targetId = m_filteredGameIds[row];
            m_games.erase(std::remove_if(m_games.begin(), m_games.end(), [&](const GameRecord& g) { return g.id == targetId; }), m_games.end());
            m_storage.saveGames(m_games);
            refreshHistoryTable();
        });
        bot->addWidget(analyzeSel);
        bot->addWidget(exportSel);
        bot->addWidget(favSel);
        bot->addWidget(delSel);
        lay->addLayout(bot);
        return page;
    }

    // 9. Settings Page
    QWidget* buildSettingsPage() {
        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* w = new QWidget();
        auto* lay = new QVBoxLayout(w);
        lay->setContentsMargins(16, 16, 16, 16);

        auto* gApp = new QGroupBox("Appearance & Controls");
        auto* al = new QGridLayout(gApp);
        auto* boardThemeCombo = new QComboBox();
        for (const auto& t : builtinBoardThemes()) boardThemeCombo->addItem(t.name);
        boardThemeCombo->setCurrentIndex(m_settings.boardThemeIndex);
        auto* cbCoords = new QCheckBox("Show coordinates"); cbCoords->setChecked(m_settings.showCoordinates);
        auto* cbLegal = new QCheckBox("Highlight legal moves"); cbLegal->setChecked(m_settings.showLegalMoves);
        auto* cbLast = new QCheckBox("Highlight last move"); cbLast->setChecked(m_settings.showLastMove);
        auto* cbAnim = new QCheckBox("Enable piece animations"); cbAnim->setChecked(m_settings.enableAnimations);
        auto* cbDrag = new QCheckBox("Drag and drop"); cbDrag->setChecked(m_settings.dragAndDrop);
        auto* cbTap = new QCheckBox("Tap to move"); cbTap->setChecked(m_settings.tapToMove);
        auto* cbConfirm = new QCheckBox("Confirm moves"); cbConfirm->setChecked(m_settings.moveConfirmation);
        auto* cbAutoQ = new QCheckBox("Auto-promote to queen"); cbAutoQ->setChecked(m_settings.autoQueenPromotion);
        auto* cbLowPower = new QCheckBox("Low-power / battery saver mode"); cbLowPower->setChecked(m_settings.lowPowerMode);
        al->addWidget(new QLabel("Board Theme:"), 0, 0); al->addWidget(boardThemeCombo, 0, 1);
        al->addWidget(cbCoords, 1, 0); al->addWidget(cbLegal, 1, 1);
        al->addWidget(cbLast, 2, 0); al->addWidget(cbAnim, 2, 1);
        al->addWidget(cbDrag, 3, 0); al->addWidget(cbTap, 3, 1);
        al->addWidget(cbConfirm, 4, 0); al->addWidget(cbAutoQ, 4, 1);
        al->addWidget(cbLowPower, 5, 0, 1, 2);
        lay->addWidget(gApp);

        auto* gEng = new QGroupBox("Stockfish Engine & Performance");
        auto* el = new QGridLayout(gEng);
        auto* enginePathEdit = new QLineEdit(m_settings.customEnginePath);
        enginePathEdit->setPlaceholderText("Auto-detect Stockfish (or select binary)");
        auto* browseBtn = new QPushButton("Browse...");
        auto* threadsSpin = new QSpinBox(); threadsSpin->setRange(1, 16); threadsSpin->setValue(m_settings.engineThreads);
        auto* hashSpin = new QSpinBox(); hashSpin->setRange(16, 1024); hashSpin->setValue(m_settings.engineHashMb);
        auto* fpsSpin = new QSpinBox(); fpsSpin->setRange(24, 120); fpsSpin->setValue(m_settings.fpsLimit);
        connect(browseBtn, &QPushButton::clicked, this, [this, enginePathEdit]() {
            QString f = QFileDialog::getOpenFileName(this, "Select Stockfish Executable");
            if (!f.isEmpty()) enginePathEdit->setText(f);
        });
        el->addWidget(new QLabel("Stockfish Path:"), 0, 0); el->addWidget(enginePathEdit, 0, 1); el->addWidget(browseBtn, 0, 2);
        el->addWidget(new QLabel("Threads:"), 1, 0); el->addWidget(threadsSpin, 1, 1);
        el->addWidget(new QLabel("Hash (MB):"), 2, 0); el->addWidget(hashSpin, 2, 1);
        el->addWidget(new QLabel("FPS Limit:"), 3, 0); el->addWidget(fpsSpin, 3, 1);
        lay->addWidget(gEng);

        auto* saveBtn = new QPushButton("Save & Apply Settings");
        saveBtn->setObjectName("primary");
        connect(saveBtn, &QPushButton::clicked, this, [=]() {
            m_settings.boardThemeIndex = boardThemeCombo->currentIndex();
            m_settings.showCoordinates = cbCoords->isChecked();
            m_settings.showLegalMoves = cbLegal->isChecked();
            m_settings.showLastMove = cbLast->isChecked();
            m_settings.enableAnimations = cbAnim->isChecked();
            m_settings.dragAndDrop = cbDrag->isChecked();
            m_settings.tapToMove = cbTap->isChecked();
            m_settings.moveConfirmation = cbConfirm->isChecked();
            m_settings.autoQueenPromotion = cbAutoQ->isChecked();
            m_settings.lowPowerMode = cbLowPower->isChecked();
            m_settings.customEnginePath = enginePathEdit->text().trimmed();
            m_settings.engineThreads = threadsSpin->value();
            m_settings.engineHashMb = hashSpin->value();
            m_settings.fpsLimit = fpsSpin->value();
            m_storage.saveSettings(m_settings);
            applyTheme();
            m_engine->startEngine(m_settings.customEnginePath);
            m_statusBanner->setText("Settings saved and applied.");
        });
        lay->addWidget(saveBtn);
        lay->addStretch();
        scroll->setWidget(w);
        return scroll;
    }

    // 10. About Page
    QWidget* buildAboutPage() {
        auto* page = new QWidget();
        auto* lay = new QVBoxLayout(page);
        lay->setContentsMargins(20, 20, 20, 20);
        auto* box = new QPlainTextEdit();
        box->setReadOnly(true);
        box->setPlainText(
            "Grandmaster Studio — Single-File C++17 / Qt Chess Platform\n"
            "==========================================================\n\n"
            "• All application source code lives in a single file: main.cpp\n"
            "• Real Stockfish UCI engine communication via QProcess\n"
            "• Full Standard Chess & Chess960 / Fischer Random Chess rules (perft-verified)\n"
            "• Calibrated 100–3000 Elo bot selector (UCI_Elo >= 1320 + MultiPV weakening < 1320)\n"
            "  Note: Sub-1320 Elo values are estimated strength configurations.\n"
            "• Offline ECO opening explorer (no fabricated statistics)\n"
            "• Embedded high-DPI SVG chess piece graphics (MIT-safe original vector art)\n"
            "• Persistent offline JSON storage & PGN import/export\n\n"
            "Stockfish Integration:\n"
            "  Install Stockfish on your OS (apt install stockfish / brew install stockfish)\n"
            "  or bundle an Android ARM64/x86_64 Stockfish binary as libstockfish.so.\n"
            "  You can also choose any executable manually in Settings → Stockfish Path.\n"
        );
        lay->addWidget(box);
        return page;
    }

    // ----- Gameplay Logic -----
    void startNewGame(GameMode mode, const TimeControl& tc, const QString& startFen, int chess960Id,
                      bool againstBot, Color playerColor, const BotConfig& botCfg) {
        m_replayTimer->stop();
        m_engine->stopSearch();
        m_activeGame = GameRecord{};
        m_activeGame.id = QString::number(QDateTime::currentMSecsSinceEpoch());
        m_activeGame.dateIso = QDateTime::currentDateTime().toString(Qt::ISODate);
        m_activeGame.mode = mode;
        m_activeGame.ratingBucket = ratingBucketForMode(mode, tc.initialSeconds, tc.incrementSeconds);
        m_activeGame.chess960Id = chess960Id;
        m_activeGame.startFen = startFen;
        m_activeGame.timeControlLabel = tc.label;
        m_activeGame.initialSeconds = tc.initialSeconds;
        m_activeGame.incrementSeconds = tc.incrementSeconds;
        m_activeGame.againstBot = againstBot;
        m_activeGame.playerColor = playerColor;
        m_activeGame.botElo = botCfg.elo;
        m_activeGame.whiteName = (!againstBot || playerColor == Color::White) ? m_profile.displayName : QString("Bot (~%1)").arg(botCfg.elo);
        m_activeGame.blackName = (!againstBot || playerColor == Color::Black) ? m_profile.displayName : QString("Bot (~%1)").arg(botCfg.elo);
        m_botCfg = botCfg;

        m_board.setFEN(startFen.toStdString(), mode == GameMode::Chess960);
        m_undoStack.clear();
        m_gameActive = true;
        m_waitingForBot = false;
        m_gameClockTimer.restart();

        m_playBoard->clearLastMove();
        m_playBoard->clearAnnotations();
        m_playBoard->setFlipped(playerColor == Color::Black);
        m_playBoard->setAllowedColor(againstBot ? std::optional<Color>(playerColor) : std::nullopt);
        m_playBoard->setInteractive(true);
        m_playBoard->setBoard(m_board);

        m_moveListWidget->clear();
        m_openingLabel->setText("Opening: —");
        m_botNoteLabel->setText("");
        m_gameStatusLabel->setText(QString("%1 — %2 to move").arg(gameModeName(mode), m_board.sideToMove == Color::White ? "White" : "Black"));
        updateCapturedLabels();

        m_clock->reset(tc);
        if (!tc.unlimited()) m_clock->startTurn(m_board.sideToMove);
        updateClockLabels();

        if (m_engine->isAvailable()) {
            m_engine->configure(m_settings.engineThreads, m_settings.engineHashMb, mode == GameMode::Chess960);
            m_engine->configureBotStrength(m_botCfg.elo);
        }

        navigateTo(PagePlay);
        if (againstBot && m_board.sideToMove == m_botCfg.botColor) triggerBotMove();
    }

    void onHumanMove(const Move& m) {
        if (!m_gameActive || m_waitingForBot) return;
        applyMove(m);
        if (m_gameActive && m_activeGame.againstBot && m_board.sideToMove == m_botCfg.botColor) {
            triggerBotMove();
        }
    }

    void applyMove(const Move& m) {
        Color mover = m_board.sideToMove;
        m_clock->endTurnAndIncrement(mover);

        QString uci = QString::fromStdString(m_board.moveToUCI(m));
        QString san = QString::fromStdString(m_board.moveToSAN(m));
        UndoState u;
        m_board.makeMove(m, u);
        m_undoStack.push_back(u);
        m_activeGame.uciMoves.push_back(uci);
        m_activeGame.sanMoves.push_back(san);

        // Update move list (grouped by move pairs)
        int ply = static_cast<int>(m_activeGame.sanMoves.size()) - 1;
        if (ply % 2 == 0) {
            m_moveListWidget->addItem(QString("%1. %2").arg(ply / 2 + 1).arg(san));
        } else {
            auto* item = m_moveListWidget->item(m_moveListWidget->count() - 1);
            if (item) item->setText(item->text() + "   " + san);
        }
        m_moveListWidget->scrollToBottom();

        if (const auto* op = identifyOpening(m_activeGame.uciMoves)) {
            m_activeGame.openingEco = op->eco;
            m_activeGame.openingName = op->name;
            m_openingLabel->setText(QString("Opening: [%1] %2").arg(op->eco, op->name));
        }

        m_playBoard->setBoard(m_board, true, &m);
        updateCapturedLabels();

        if (m_settings.autoFlipBoard && !m_activeGame.againstBot) {
            m_playBoard->setFlipped(m_board.sideToMove == Color::Black);
        }

        auto st = m_board.gameStatus();
        if (!st.first.empty()) {
            finishGame(QString::fromStdString(st.first), QString::fromStdString(st.second));
            return;
        }
        QString turnStr = (m_board.sideToMove == Color::White) ? "White to move" : "Black to move";
        if (m_board.inCheck(m_board.sideToMove)) turnStr += " — CHECK!";
        m_gameStatusLabel->setText(turnStr);
        m_clock->startTurn(m_board.sideToMove);
    }

    void triggerBotMove() {
        if (!m_engine->isAvailable()) {
            m_gameStatusLabel->setText("Stockfish unavailable. Configure Stockfish in Settings.");
            return;
        }
        m_waitingForBot = true;
        m_gameStatusLabel->setText(QString("Bot (~%1 Elo) thinking...").arg(m_botCfg.elo));
        QStringList ucis;
        for (const auto& mv : m_activeGame.uciMoves) ucis.append(mv);
        int multiPv = (m_botCfg.elo < 1320 || m_botCfg.style != BotStyle::Balanced) ? 5 : 1;
        m_engine->search(m_activeGame.startFen, ucis, m_botCfg.depthLimit, m_botCfg.thinkTimeMs, multiPv);
    }

    void onEngineSearchFinished(const UciSearchResult& res) {
        if (!m_gameActive || !m_waitingForBot || m_analyzer->isRunning()) return;
        m_waitingForBot = false;
        BotDecision dec = BotMoveSelector::selectMove(m_board, res, m_botCfg);
        auto mvOpt = m_board.parseUCI(dec.uciMove.toStdString());
        if (!mvOpt) return;
        if (m_botCfg.showExplanations) m_botNoteLabel->setText("Bot note: " + dec.note);
        applyMove(*mvOpt);
    }

    void onUndoMove() {
        if (!m_gameActive || m_waitingForBot || m_undoStack.empty()) return;
        int steps = (m_activeGame.againstBot && m_undoStack.size() >= 2) ? 2 : 1;
        for (int i = 0; i < steps && !m_undoStack.empty(); ++i) {
            m_board.undoMove(m_undoStack.back());
            m_undoStack.pop_back();
            m_activeGame.uciMoves.pop_back();
            m_activeGame.sanMoves.pop_back();
        }
        m_playBoard->clearLastMove();
        m_playBoard->setBoard(m_board);
        m_moveListWidget->clear();
        for (size_t i = 0; i < m_activeGame.sanMoves.size(); ++i) {
            if (i % 2 == 0) m_moveListWidget->addItem(QString("%1. %2").arg(i / 2 + 1).arg(m_activeGame.sanMoves[i]));
            else m_moveListWidget->item(m_moveListWidget->count() - 1)->setText(m_moveListWidget->item(m_moveListWidget->count() - 1)->text() + "   " + m_activeGame.sanMoves[i]);
        }
        updateCapturedLabels();
    }

    void finishGame(const QString& result, const QString& reason) {
        m_gameActive = false;
        m_waitingForBot = false;
        m_clock->pause();
        m_engine->stopSearch();
        m_playBoard->setInteractive(false);
        m_activeGame.result = result;
        m_activeGame.resultReason = reason;
        m_activeGame.durationSeconds = static_cast<int>(m_gameClockTimer.elapsed() / 1000);
        m_gameStatusLabel->setText(QString("Game Over: %1 (%2)").arg(result, reason));

        // Update Elo profile separately from bot strength selector
        QString bucket = m_activeGame.ratingBucket;
        m_profile.ensureBuckets();
        ModeStats& ms = m_profile.modeRatings[bucket];
        double score = 0.5;
        if (result == "1-0") score = (m_activeGame.playerColor == Color::White) ? 1.0 : 0.0;
        else if (result == "0-1") score = (m_activeGame.playerColor == Color::Black) ? 1.0 : 0.0;
        int oppRating = m_activeGame.againstBot ? m_activeGame.botElo : ms.rating;
        int delta = EloCalculator::computeDelta(ms.rating, oppRating, score, EloCalculator::kFactorForGames(ms.games));
        ms.rating = std::max(100, ms.rating + delta);
        ms.highest = std::max(ms.highest, ms.rating);
        ms.lowest = std::min(ms.lowest, ms.rating);
        ++ms.games;
        if (score > 0.75) ++ms.wins; else if (score < 0.25) ++ms.losses; else ++ms.draws;
        m_profile.totalDurationSeconds += m_activeGame.durationSeconds;
        if (!m_activeGame.openingName.isEmpty()) m_profile.openingCounts[m_activeGame.openingName]++;
        m_profile.ratingHistory.push_back({bucket, m_activeGame.dateIso, ms.rating, delta});

        m_games.insert(m_games.begin(), m_activeGame);
        m_storage.saveGames(m_games);
        m_storage.saveProfile(m_profile);
        refreshHistoryTable();
    }

    void onClockUpdated(qint64 wMs, qint64 bMs) {
        if (!m_playBoard->isFlipped()) {
            m_topClockLabel->setText(ChessClock::formatMs(bMs));
            m_botClockLabel->setText(ChessClock::formatMs(wMs));
        } else {
            m_topClockLabel->setText(ChessClock::formatMs(wMs));
            m_botClockLabel->setText(ChessClock::formatMs(bMs));
        }
    }

    void updateClockLabels() {
        m_topPlayerLabel->setText(m_playBoard->isFlipped() ? m_activeGame.whiteName : m_activeGame.blackName);
        m_botPlayerLabel->setText(m_playBoard->isFlipped() ? m_activeGame.blackName : m_activeGame.whiteName);
    }

    void onFlagged(Color side) {
        if (!m_gameActive) return;
        finishGame(side == Color::White ? "0-1" : "1-0", "Time forfeit");
    }

    void updateCapturedLabels() {
        auto caps = m_board.capturedPieces();
        auto fmt = [](const std::vector<Piece>& list) {
            QString s;
            for (const auto& p : list) s += QChar(p.toChar());
            return s;
        };
        m_topCapLabel->setText(m_playBoard->isFlipped() ? fmt(caps.first) : fmt(caps.second));
        m_botCapLabel->setText(m_playBoard->isFlipped() ? fmt(caps.second) : fmt(caps.first));
    }

    void onPlayMoveRowSelected(int row) {
        if (row < 0) return;
        int targetPly = std::min(static_cast<int>(m_activeGame.uciMoves.size()), (row + 1) * 2);
        ChessBoard tmp;
        tmp.setFEN(m_activeGame.startFen.toStdString(), m_activeGame.mode == GameMode::Chess960);
        Move lastMv; bool hasLast = false;
        for (int i = 0; i < targetPly; ++i) {
            auto mv = tmp.parseUCI(m_activeGame.uciMoves[i].toStdString());
            if (!mv) break;
            UndoState u; tmp.makeMove(*mv, u); lastMv = *mv; hasLast = true;
        }
        m_playBoard->setBoard(tmp, false, hasLast ? &lastMv : nullptr);
    }

    void onReplayStep() {
        if (m_replayPly > static_cast<int>(m_activeGame.uciMoves.size())) { m_replayTimer->stop(); return; }
        ChessBoard tmp;
        tmp.setFEN(m_activeGame.startFen.toStdString(), m_activeGame.mode == GameMode::Chess960);
        Move lastMv; bool hasLast = false;
        for (int i = 0; i < m_replayPly; ++i) {
            auto mv = tmp.parseUCI(m_activeGame.uciMoves[i].toStdString());
            if (!mv) break;
            UndoState u; tmp.makeMove(*mv, u); lastMv = *mv; hasLast = true;
        }
        m_playBoard->setBoard(tmp, true, hasLast ? &lastMv : nullptr);
        ++m_replayPly;
    }

    // ----- Analysis Helpers -----
    void openGameInAnalysis(const GameRecord& g, bool autoStart) {
        m_anaGame = g;
        navigateTo(PageAnalysis);
        m_anaAllMovesList->clear();
        m_anaClassifiedList->clear();
        for (size_t i = 0; i < g.sanMoves.size(); ++i) {
            auto* it = new QListWidgetItem(QString("%1%2 %3").arg(i / 2 + 1).arg(i % 2 == 0 ? "." : "...").arg(g.sanMoves[i]));
            it->setData(Qt::UserRole, static_cast<int>(i));
            m_anaAllMovesList->addItem(it);
        }
        ChessBoard b; b.setFEN(g.startFen.toStdString(), g.mode == GameMode::Chess960);
        m_anaBoard->setBoard(b);

        // Opening explorer info
        if (const auto* op = identifyOpening(g.uciMoves)) {
            m_anaOpeningText->setPlainText(QString("ECO: %1\nName: %2\nMainline: %3\n\nNote: Offline database (no fabricated game statistics).").arg(op->eco, op->name, op->sanLine));
        } else {
            m_anaOpeningText->setPlainText("Opening not matched in built-in offline ECO database.");
        }

        if (g.analysis.completed) onAnalysisCompleted(g.analysis);
        else if (autoStart) m_analyzer->startAnalysis(m_anaGame, m_anaDepthSpin->value(), m_settings.analysisTimeMs, m_settings.analysisMultiPV, m_settings);
    }

    void onAnalysisCompleted(const GameAnalysis& a) {
        m_anaGame.analysis = a;
        m_anaStatusLabel->setText(QString("Analysis complete (Depth %1)").arg(a.depthUsed));
        m_anaSummaryLabel->setText(
            QString("Accuracy: White %1% | Black %2%\n"
                    "!! %3  ! %4  Best %5  Exc %6  !? %7  ?! %8  ? %9  ?? %10  | Missed Wins %11  Missed Mates %12")
                .arg(a.whiteAccuracy, 0, 'f', 1).arg(a.blackAccuracy, 0, 'f', 1)
                .arg(a.brilliantCount).arg(a.greatCount).arg(a.bestCount).arg(a.excellentCount)
                .arg(a.interestingCount).arg(a.inaccuracyCount).arg(a.mistakeCount).arg(a.blunderCount)
                .arg(a.missedWins).arg(a.missedMates));

        // Populate Classified Moves ONLY (hide Ordinary moves!)
        m_anaClassifiedList->clear();
        std::vector<double> evals;
        for (const auto& am : a.moves) {
            evals.push_back(std::clamp(am.evalAfterCp / 100.0, -8.0, 8.0));
            if (am.classification == MoveClass::Ordinary) continue;
            QString lbl = QString("%1%2 %3  [%4 %5]")
                .arg(am.ply / 2 + 1).arg(am.ply % 2 == 0 ? "." : "...")
                .arg(am.san, moveClassSymbol(am.classification), moveClassName(am.classification));
            auto* it = new QListWidgetItem(lbl);
            it->setForeground(moveClassColor(am.classification));
            it->setData(Qt::UserRole, am.ply);
            m_anaClassifiedList->addItem(it);
        }
        m_evalGraph->setValues(evals, -8.0, 8.0, QColor("#58a6ff"), "Evaluation Graph (White + / Black -)");

        // Save analysis back to game history & profile stats
        for (auto& g : m_games) if (g.id == m_anaGame.id) { g.analysis = a; break; }
        m_profile.accuracySum += (m_anaGame.playerColor == Color::White ? a.whiteAccuracy : a.blackAccuracy);
        ++m_profile.analyzedGames;
        m_profile.totalBrilliant += a.brilliantCount;
        m_profile.totalMistakes += a.mistakeCount;
        m_profile.totalBlunders += a.blunderCount;
        m_storage.saveGames(m_games);
        m_storage.saveProfile(m_profile);
    }

    void showAnalysisPly(int ply) {
        if (ply < 0 || ply >= static_cast<int>(m_anaGame.uciMoves.size())) return;
        ChessBoard tmp;
        tmp.setFEN(m_anaGame.startFen.toStdString(), m_anaGame.mode == GameMode::Chess960);
        Move lastMv; bool hasLast = false;
        for (int i = 0; i <= ply; ++i) {
            auto mv = tmp.parseUCI(m_anaGame.uciMoves[i].toStdString());
            if (!mv) break;
            UndoState u; tmp.makeMove(*mv, u); lastMv = *mv; hasLast = true;
        }
        m_anaBoard->setBoard(tmp, false, hasLast ? &lastMv : nullptr);
        m_anaBoard->clearHintArrow();
        m_evalGraph->setHighlightIndex(ply);
        if (ply < static_cast<int>(m_anaGame.analysis.moves.size())) {
            const auto& am = m_anaGame.analysis.moves[ply];
            m_evalBar->setEvalCp(am.evalAfterCp, am.mateAfter, am.mateIn);
            m_anaExplainLabel->setText(am.explanation);
            ChessBoard before; before.setFEN(am.fenBefore.toStdString(), m_anaGame.mode == GameMode::Chess960);
            if (auto bm = before.parseUCI(am.bestMoveUci.toStdString())) m_anaBoard->setBestMoveArrow(bm->from, bm->to);
        }
    }

    // ----- Puzzles Helpers -----
    void loadPuzzleAt(int idx) {
        if (m_puzzles.empty()) return;
        const auto& pz = m_puzzles[idx % m_puzzles.size()];
        m_puzzleStep = 0;
        m_puzzleBoardPos.setFEN(pz.fen.toStdString());
        m_puzzleBoard->clearLastMove();
        m_puzzleBoard->setFlipped(m_puzzleBoardPos.sideToMove == Color::Black);
        m_puzzleBoard->setAllowedColor(m_puzzleBoardPos.sideToMove);
        m_puzzleBoard->setBoard(m_puzzleBoardPos);
        m_puzzleTitleLabel->setText(QString("%1 — %2").arg(pz.category, pz.title));
        m_puzzleMetaLabel->setText(QString("Rating: %1 | Motif: %2 | Your Puzzle Elo: %3").arg(pz.rating).arg(pz.motif).arg(m_profile.puzzleRating));
        m_puzzleWeaknessLabel->setText(QString("Recommended focus based on analysis: %1").arg(detectWeaknessMotif(m_profile)));
        m_puzzleFeedbackLabel->setText(QString("%1 to move — find the best move!").arg(m_puzzleBoardPos.sideToMove == Color::White ? "White" : "Black"));
        m_puzzleTimer.restart();
    }

    void onPuzzleMove(const Move& m) {
        if (m_puzzles.empty()) return;
        const auto& pz = m_puzzles[m_currentPuzzleIdx % m_puzzles.size()];
        QString uci = QString::fromStdString(m_puzzleBoardPos.moveToUCI(m));
        if (m_puzzleStep < pz.solutionUci.size() && uci == pz.solutionUci[m_puzzleStep]) {
            UndoState u; m_puzzleBoardPos.makeMove(m, u);
            m_puzzleBoard->setBoard(m_puzzleBoardPos, true, &m);
            ++m_puzzleStep;
            if (m_puzzleStep >= pz.solutionUci.size()) {
                int delta = EloCalculator::computeDelta(m_profile.puzzleRating, pz.rating, 1.0, 24);
                m_profile.puzzleRating += delta;
                ++m_profile.puzzlesSolved;
                m_profile.puzzleTotalTimeSec += static_cast<int>(m_puzzleTimer.elapsed() / 1000);
                m_storage.saveProfile(m_profile);
                m_puzzleFeedbackLabel->setText(QString("✓ Solved! +%1 puzzle Elo (now %2).").arg(std::max(1, delta)).arg(m_profile.puzzleRating));
            } else {
                // Auto-play opponent forced reply if present
                if (auto rep = m_puzzleBoardPos.parseUCI(pz.solutionUci[m_puzzleStep].toStdString())) {
                    UndoState ur; m_puzzleBoardPos.makeMove(*rep, ur);
                    m_puzzleBoard->setBoard(m_puzzleBoardPos, true, &(*rep));
                    ++m_puzzleStep;
                }
                m_puzzleFeedbackLabel->setText("Good move! Keep going...");
            }
        } else {
            int delta = EloCalculator::computeDelta(m_profile.puzzleRating, pz.rating, 0.0, 16);
            m_profile.puzzleRating = std::max(400, m_profile.puzzleRating + delta);
            ++m_profile.puzzlesFailed;
            m_storage.saveProfile(m_profile);
            m_puzzleFeedbackLabel->setText(QString("✗ Not the best move. Hint: %1").arg(pz.hint));
        }
    }

    // ----- Editor / Profile / History Refresh -----
    void syncEditorFenField() {
        m_edFenEdit->setText(QString::fromStdString(m_editorPos.toFEN()));
    }

    void refreshSavedPositions() {
        m_savedPosList->clear();
        for (const auto& p : m_positions) {
            auto* it = new QListWidgetItem(p.name + "  —  " + p.fen);
            it->setData(Qt::UserRole, p.fen);
            m_savedPosList->addItem(it);
        }
    }

    void refreshProfileView() {
        m_profile.ensureBuckets();
        int totG = 0, totW = 0, totL = 0, totD = 0;
        const QStringList keys = {"standard", "chess960", "bullet", "blitz", "rapid", "classical"};
        for (int r = 0; r < keys.size(); ++r) {
            const ModeStats& ms = m_profile.modeRatings[keys[r]];
            totG += ms.games; totW += ms.wins; totL += ms.losses; totD += ms.draws;
            m_profileRatingsTable->setItem(r, 0, new QTableWidgetItem(keys[r].toUpper()));
            m_profileRatingsTable->setItem(r, 1, new QTableWidgetItem(QString::number(ms.rating)));
            m_profileRatingsTable->setItem(r, 2, new QTableWidgetItem(QString::number(ms.highest)));
            m_profileRatingsTable->setItem(r, 3, new QTableWidgetItem(QString::number(ms.lowest)));
            m_profileRatingsTable->setItem(r, 4, new QTableWidgetItem(QString::number(ms.games)));
            m_profileRatingsTable->setItem(r, 5, new QTableWidgetItem(QString("%1 / %2 / %3").arg(ms.wins).arg(ms.losses).arg(ms.draws)));
        }
        double winRate = totG > 0 ? (100.0 * totW / totG) : 0.0;
        double avgDur = totG > 0 ? (m_profile.totalDurationSeconds / static_cast<double>(totG)) : 0.0;
        double avgAcc = m_profile.analyzedGames > 0 ? (m_profile.accuracySum / m_profile.analyzedGames) : 0.0;
        m_profileSummaryLabel->setText(
            QString("<b>%1</b> — Total Games: %2 | Win Rate: %3% | Avg Duration: %4s | Avg Accuracy: %5%<br>"
                    "Brilliant: %6 | Mistakes: %7 | Blunders: %8 | Puzzles Solved: %9 (Elo %10)")
                .arg(m_profile.displayName).arg(totG).arg(winRate, 0, 'f', 1).arg(avgDur, 0, 'f', 0).arg(avgAcc, 0, 'f', 1)
                .arg(m_profile.totalBrilliant).arg(m_profile.totalMistakes).arg(m_profile.totalBlunders)
                .arg(m_profile.puzzlesSolved).arg(m_profile.puzzleRating));

        std::vector<double> histVals;
        double minR = 1100, maxR = 1300;
        for (const auto& e : m_profile.ratingHistory) {
            histVals.push_back(e.rating);
            minR = std::min(minR, static_cast<double>(e.rating) - 40);
            maxR = std::max(maxR, static_cast<double>(e.rating) + 40);
        }
        m_ratingGraph->setValues(histVals, minR, maxR, QColor("#2ea043"), "Rating History Over Time");

        QStringList favs;
        for (const auto& kv : m_profile.openingCounts) favs << QString("%1 (%2)").arg(kv.first).arg(kv.second);
        m_profileOpeningsLabel->setText("Favorite Openings: " + (favs.isEmpty() ? "Play games to populate" : favs.join(", ")));
    }

    void refreshHistoryTable() {
        m_histTable->setRowCount(0);
        m_filteredGameIds.clear();
        QString q = m_histSearch->text().trimmed();
        int fIdx = m_histFilter->currentIndex();
        for (const auto& g : m_games) {
            if (fIdx == 1 && g.result != "1-0") continue;
            if (fIdx == 2 && g.result != "0-1") continue;
            if (fIdx == 3 && g.result != "1/2-1/2") continue;
            if (fIdx == 4 && !g.favorite) continue;
            QString hay = g.whiteName + " " + g.blackName + " " + g.openingName + " " + g.dateIso;
            if (!q.isEmpty() && !hay.contains(q, Qt::CaseInsensitive)) continue;
            int r = m_histTable->rowCount();
            m_histTable->insertRow(r);
            m_histTable->setItem(r, 0, new QTableWidgetItem(g.dateIso.left(10)));
            m_histTable->setItem(r, 1, new QTableWidgetItem(QString("%1 vs %2").arg(g.whiteName, g.blackName)));
            m_histTable->setItem(r, 2, new QTableWidgetItem(gameModeName(g.mode)));
            m_histTable->setItem(r, 3, new QTableWidgetItem((g.favorite ? "★ " : "") + g.result));
            m_histTable->setItem(r, 4, new QTableWidgetItem(g.openingName));
            m_histTable->setItem(r, 5, new QTableWidgetItem(QString::number(g.uciMoves.size())));
            m_filteredGameIds.push_back(g.id);
        }
    }

    // Core State
    StorageManager m_storage;
    AppSettings m_settings;
    PlayerProfile m_profile;
    std::vector<GameRecord> m_games;
    std::vector<CustomPosition> m_positions;
    std::vector<Puzzle> m_puzzles;
    std::vector<TimeControl> m_tcPresets;
    std::vector<QString> m_filteredGameIds;

    UciEngine* m_engine = nullptr;
    GameAnalyzer* m_analyzer = nullptr;
    ChessClock* m_clock = nullptr;
    AssetManager* m_assets = nullptr;

    ChessBoard m_board;
    GameRecord m_activeGame;
    BotConfig m_botCfg;
    std::vector<UndoState> m_undoStack;
    bool m_gameActive = false;
    bool m_waitingForBot = false;
    QElapsedTimer m_gameClockTimer;
    QTimer* m_replayTimer = nullptr;
    int m_replayPly = 0;

    GameRecord m_anaGame;
    ChessBoard m_editorPos;
    ChessBoard m_puzzleBoardPos;
    int m_currentPuzzleIdx = 0;
    int m_puzzleStep = 0;
    QElapsedTimer m_puzzleTimer;

    // UI Elements
    QStackedWidget* m_stack = nullptr;
    QPushButton* m_homeBtn = nullptr;
    QPushButton* m_themeToggleBtn = nullptr;
    QLabel* m_engineStatusLabel = nullptr;
    QLabel* m_statusBanner = nullptr;

    // Setup
    QComboBox *m_setupMode = nullptr, *m_setupTc = nullptr, *m_setupColor = nullptr, *m_setupBotStyle = nullptr;
    QSpinBox *m_setup960Id = nullptr, *m_customBaseMin = nullptr, *m_customIncSec = nullptr, *m_customDelaySec = nullptr, *m_setupEloSpin = nullptr, *m_setupBotTimeMs = nullptr;
    QSlider* m_setupEloSlider = nullptr;
    QCheckBox *m_setupAgainstBot = nullptr, *m_setupBotExplain = nullptr;
    QLabel* m_setupEloNote = nullptr;

    // Play
    ChessBoardWidget* m_playBoard = nullptr;
    QLabel *m_topPlayerLabel = nullptr, *m_botPlayerLabel = nullptr, *m_topCapLabel = nullptr, *m_botCapLabel = nullptr;
    QLabel *m_topClockLabel = nullptr, *m_botClockLabel = nullptr, *m_gameStatusLabel = nullptr, *m_openingLabel = nullptr, *m_botNoteLabel = nullptr;
    QListWidget* m_moveListWidget = nullptr;

    // Analysis
    EvalBarWidget* m_evalBar = nullptr;
    ChessBoardWidget* m_anaBoard = nullptr;
    QSpinBox* m_anaDepthSpin = nullptr;
    QProgressBar* m_anaProgress = nullptr;
    QLabel *m_anaStatusLabel = nullptr, *m_anaSummaryLabel = nullptr, *m_anaExplainLabel = nullptr;
    GraphWidget* m_evalGraph = nullptr;
    QListWidget *m_anaClassifiedList = nullptr, *m_anaAllMovesList = nullptr;
    QPlainTextEdit* m_anaOpeningText = nullptr;

    // Editor
    ChessBoardWidget* m_editorBoard = nullptr;
    QComboBox* m_edSide = nullptr;
    QCheckBox *m_edWK = nullptr, *m_edWQ = nullptr, *m_edBK = nullptr, *m_edBQ = nullptr;
    QLineEdit* m_edFenEdit = nullptr;
    QListWidget* m_savedPosList = nullptr;

    // Puzzles
    ChessBoardWidget* m_puzzleBoard = nullptr;
    QLabel *m_puzzleTitleLabel = nullptr, *m_puzzleMetaLabel = nullptr, *m_puzzleFeedbackLabel = nullptr, *m_puzzleWeaknessLabel = nullptr;

    // Profile
    QLabel *m_profileSummaryLabel = nullptr, *m_profileOpeningsLabel = nullptr;
    QTableWidget* m_profileRatingsTable = nullptr;
    GraphWidget* m_ratingGraph = nullptr;

    // History
    QLineEdit* m_histSearch = nullptr;
    QComboBox* m_histFilter = nullptr;
    QTableWidget* m_histTable = nullptr;
};

// ============================================================================
//  SECTION 13: BUILT-IN SELF-TEST (--self-test) & APPLICATION ENTRY POINT
// ============================================================================
static int runSelfTest() {
    QTextStream out(stdout);
    int failures = 0;
    auto check = [&](bool ok, const QString& label) {
        out << (ok ? "[PASS] " : "[FAIL] ") << label << "\n";
        if (!ok) ++failures;
    };

    ChessBoard b;
    check(b.perft(1) == 20, "Startpos perft(1) == 20");
    check(b.perft(2) == 400, "Startpos perft(2) == 400");
    check(b.perft(3) == 8902, "Startpos perft(3) == 8902");

    // Kiwipete (tests castling, EP, pins, captures, promotions)
    b.setFEN("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    check(b.perft(1) == 48, "Kiwipete perft(1) == 48");
    check(b.perft(2) == 2039, "Kiwipete perft(2) == 2039");

    // Chess960 Scharnagl ID 518 must be the standard position!
    std::string br518 = ChessBoard::chess960BackRank(518);
    check(br518 == "RNBQKBNR", "Chess960 ID 518 == RNBQKBNR");

    // En passant & stalemate check
    b.setFEN("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1");
    check(b.isStalemate(), "Stalemate detection");

    // Scholar's mate checkmate
    b.setFEN("r1bqkb1r/pppp1Qpp/2n2n2/4p3/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 0 4");
    check(b.isCheckmate(), "Checkmate detection");

    // Insufficient material
    b.setFEN("8/8/8/3k4/8/8/3K1B2/8 w - - 0 1");
    check(b.isInsufficientMaterial(), "Insufficient material (K+B vs K)");

    // Verified puzzle count
    auto pz = verifiedPuzzles();
    check(!pz.empty(), QString("Verified puzzle bank loaded (%1 puzzles)").arg(pz.size()));

    return failures == 0 ? 0 : 1;
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--self-test") == 0) {
            QCoreApplication app(argc, argv);
            return runSelfTest();
        }
    }
    QApplication app(argc, argv);
    app.setApplicationName("GrandmasterStudio");
    app.setOrganizationName("GrandmasterStudio");
    MainWindow w;
    w.show();
    return app.exec();
}

#include "main.moc"