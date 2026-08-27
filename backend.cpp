
#include <bits/stdc++.h>

class GameState;
class Strategy;
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<ll, ll> ii;
typedef vector<ll> vi;
typedef vector<vi> vvi;
typedef vector<ii> vii;
typedef vector<vii> vvii;
typedef vector<bool> vb;
typedef vector<vb> vvb;
typedef vector<ld> vd;
typedef vector<vd> vvd;
typedef vector<string> vs;

#define x first
#define y second
#define pb push_back
#define eb emplace_back
#define rep(i,a,b) for(auto i=(a); i<(b); ++i)
#define REP(i,n) rep(i,0,n)
#define all(v) begin(v), end(v)
#define sz(v) ((int) (v).size())
#define rs resize

// Start on 0, 1/4 * num_spaces - 1, etc.
const int spaces_per_player = 10;
const int max_players = 4;
const int num_spaces = max_players * spaces_per_player;
const int num_pawns = 4;
const int dice_sides = 6;


random_device rd; mt19937 gen(rd());
uniform_int_distribution<int> dice(1, dice_sides);
uniform_int_distribution<int> randPlayer(0, max_players); // Generate integers between 1 and 9 inclusive.

typedef int Player;
#define None (-1)

enum MoveType {
    MoveOnBoard,
    AddToBoard,
    ReturnToBase,
    MoveInBase,
    NoMove
};

class Move {
public:
    const MoveType type;
    const Player executingPlayer;
    const Player destroysPawn;
    const int targetBoardIndex;
    const int targetHomeBaseIndex;
    const int prevBoardIndex;
    const int prevHomeBaseIndex;

    Move(MoveType type, Player executing_player, Player destroys_pawn, int target_board_index,
        int target_home_base_index, int prev_board_index, int prev_home_base_index)
        : type(type),
          executingPlayer(executing_player),
          destroysPawn(destroys_pawn),
          targetBoardIndex(target_board_index),
          targetHomeBaseIndex(target_home_base_index),
          prevBoardIndex(prev_board_index),
          prevHomeBaseIndex(prev_home_base_index) {
    }
};

class Strategy {
public:
    int strategyIndex;
    Player activePlayer;
    string description = "invalid";

    virtual int getMoveIndex(const GameState &gamestate, const vector<Move> &move, const int diceRoll) {
        assert(false);
    }

    void setActivePlayer(Player player) {
        activePlayer = player;
    }
};

class GameState {
public:
    int activePlayerCount;
    vector<Player> boardState;
    vector<vector<bool>> homeBaseFilled;
    vector<int> playerPawnsInStock;

    GameState(const vector<Strategy*> &strategies) {
        activePlayerCount = strategies.size();
        for (int i = 0; i < activePlayerCount; i++) {
            strategies[i]->setActivePlayer(i);
        }

        boardState = vector(num_spaces, None);
        homeBaseFilled = vector(max_players, vector(num_pawns, false));
        playerPawnsInStock = vector(max_players, num_pawns);
    }

    Player hasWon() {
        for (int i = max_players - 1; i >= 0; i--) {
            bool done = true;
            for (const bool x : homeBaseFilled[i]) done &= x;
            if (done) return (i);
        }
        return None;
    }

    void executeMove(const Move &move) {
        switch (move.type) {
            case NoMove: {
                // ...What did you expect
                break;
            }
            case AddToBoard: {
                playerPawnsInStock[move.executingPlayer]--;

                Player destroyedDuringAddToBoard = move.destroysPawn;
                if (destroyedDuringAddToBoard != None)
                    playerPawnsInStock[destroyedDuringAddToBoard]++;

                boardState[move.targetBoardIndex] = move.executingPlayer;
                break;
            }
            case MoveOnBoard: {
                Player destroyedDuringMoveOnBoard = move.destroysPawn;
                if (destroyedDuringMoveOnBoard != None)
                    playerPawnsInStock[destroyedDuringMoveOnBoard]++;

                boardState[move.targetBoardIndex] = move.executingPlayer;
                boardState[move.prevBoardIndex] = None;
                break;
            }
            case ReturnToBase: {
                homeBaseFilled[move.executingPlayer][move.targetHomeBaseIndex] = true;
                boardState[move.prevBoardIndex] = None;
                break;
            }
            case MoveInBase: {
                homeBaseFilled[move.executingPlayer][move.prevHomeBaseIndex] = false;
                homeBaseFilled[move.executingPlayer][move.targetHomeBaseIndex] = true;
                break;
            }
        }
    }

    vector<Move> availableMoves(Player activePlayer, int thrownNumber) {
        if (activePlayer == None) return {};
        vector<Move> moves;

        // Add new pawn to board
        if (thrownNumber == dice_sides && playerPawnsInStock[activePlayer] > 0) {
            moves.eb(AddToBoard, activePlayer, boardState[startIndex(activePlayer)], startIndex(activePlayer), -1, -1, -1);
        }

        // Check all pawns on board
        for (int i = 0; i < num_spaces; i++) {
            if (boardState[i] != activePlayer) continue;

            pair<int, int> move = attemptNormalMove(activePlayer, i, thrownNumber);
            if (move.first == -1 && move.second == -1) continue;
            Player destroyedPlayer = None;
            if (move.first != -1) destroyedPlayer = boardState[move.first];

            moves.eb(
                move.first != -1 ? MoveOnBoard : ReturnToBase,
                activePlayer,
                destroyedPlayer,
                move.first,
                move.second,
                i,
                -1
            );
        }

        bool allMovesHitSelf = true;
        for (Move m : moves) allMovesHitSelf &= m.destroysPawn == activePlayer;

        // Check home base moves
        for (int i = 0; i < num_pawns; i++) {
            if (!homeBaseFilled[activePlayer][i]) continue;

            int newHomeBaseIndex = attemptHomeBaseMove(activePlayer, i, thrownNumber);
            if (newHomeBaseIndex == -1) continue;

            moves.eb(MoveInBase, activePlayer, None, -1, newHomeBaseIndex, -1, i);
        }

        if (allMovesHitSelf && !moves.empty()) {
            moves.eb(NoMove, activePlayer, None, -1, -1, -1, -1);
        }

        return moves;
    }

    int distanceFromStart(const Player &player, int boardIndex) const {
        int d = (boardIndex + num_spaces - startIndex(player)) % num_spaces;
        return d;
    }

    int startIndex(const Player &player) const {
        if (player == None) return -1;
        int s = player * spaces_per_player;
        return s;
    }

    int lastBeforeHomeIndex(Player player) {
        if (player == None) return -1;
        int s = (player * spaces_per_player - 1 + num_spaces) % num_spaces;
        return s;
    }

    /// first is board index, second is home base index. If both -1, no move possible
    pair<int, int> attemptNormalMove(Player player, int currentBoardIndex, int tilesToMove) {
        int newIndexOnBoard = (currentBoardIndex + tilesToMove) % num_spaces;

        if (currentBoardIndex <= lastBeforeHomeIndex(player) && (newIndexOnBoard > lastBeforeHomeIndex(player) || newIndexOnBoard < currentBoardIndex)) {
            int homeBaseTiles = newIndexOnBoard > lastBeforeHomeIndex(player) 
                ? newIndexOnBoard - lastBeforeHomeIndex(player)
                : newIndexOnBoard + 1;
            return make_pair(-1, attemptHomeBaseMove(player, -1, homeBaseTiles));
        }

        return make_pair(newIndexOnBoard, -1);
    }

    int attemptHomeBaseMove(Player player, int currentHomeBaseIndex, int tilesToMove) {
        bool dirIsIncreasing = true;
        int nextHomeBaseIndex = currentHomeBaseIndex;
        while (tilesToMove > 0) {
            if (dirIsIncreasing) {
                int tilesMoved = min(tilesToMove, num_pawns - nextHomeBaseIndex - 1);
                nextHomeBaseIndex += tilesMoved;
                tilesToMove -= tilesMoved;
            }
            else {
                int tilesMoved = min(tilesToMove, nextHomeBaseIndex);
                nextHomeBaseIndex -= tilesMoved;
                tilesToMove -= tilesMoved;
            }
            dirIsIncreasing = !dirIsIncreasing;
        }

        if (homeBaseFilled[player][nextHomeBaseIndex] && nextHomeBaseIndex != currentHomeBaseIndex) return -1;
        else return nextHomeBaseIndex;
    }
};
