// strategie_verwoerd.cpp
// Implementatie van de optimale Mens-Erger-Je-Niet strategie:
//   1. Pionnen spreiden  — hou meerdere pionnen actief op het bord
//   2. Snel een tweede pion op het bord
//   3. Veiligheidsafstand bewaken — vermijd bedreigde posities
//   4. Strategisch slaan — alleen slaan als je daarna veilig staat
//   5. Finish voorrang — dreigde pionnen naar de thuisbasis

class VerwoerdStrategy : public Strategy {
public:
    VerwoerdStrategy(int index) {
        strategyIndex = index;
        description = "verwoerd's optimale spreidingsstrategie";
    };

    // Controleer of een bordpositie bedreigd wordt door een vijandelijke pion
    // binnen één dobbelworp (1 t/m dice_sides stappen terug).
    bool isThreatened(const GameState &gamestate, int boardIndex) {
        for (int steps = 1; steps <= dice_sides; steps++) {
            int checkIndex = (boardIndex - steps + num_spaces) % num_spaces;
            Player pawn = gamestate.boardState[checkIndex];
            if (pawn != None && pawn != activePlayer) return true;
        }
        return false;
    }

    // Tel hoeveel eigen pionnen op het bord staan.
    int countOwnPawnsOnBoard(const GameState &gamestate) {
        int count = 0;
        for (int i = 0; i < num_spaces; i++) {
            if (gamestate.boardState[i] == activePlayer) count++;
        }
        return count;
    }

    int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceRoll) override {

        // ── Prioriteit 1: Spreiding — zó snel mogelijk een tweede pion op het bord ──
        // Als we minder dan 2 pionnen op het bord hebben, forceren we nieuwe pionnen
        // het bord op. Dit maximaliseert flexibiliteit en vermindert kwetsbaarheid.
        int pawnsOnBoard = countOwnPawnsOnBoard(gamestate);

        if (pawnsOnBoard < 2) {
            for (int i = 0; i < moves.size(); i++) {
                if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
                    return i;
                }
            }
        }

        // ── Prioriteit 2: Strategisch slaan ──
        // Sla vijandelijke pionnen, maar prefereer zetten waarbij je eigen pion
        // na de slag op een veilige positie belandt. Onder de slagen kiezen we
        // degene die de minst ver gevorderde eigen pion verplaatst (spreiding).
        int bestSafeCapture = -1;
        int bestSafeCaptureDist = INT_MAX;

        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].destroysPawn == None) continue;
            if (moves[i].destroysPawn == activePlayer) continue;

            // Controleer of de doelpositie veilig is
            if (moves[i].targetBoardIndex != -1 &&
                !isThreatened(gamestate, moves[i].targetBoardIndex)) {
                int dist = (moves[i].prevBoardIndex == -1)
                    ? INT_MAX
                    : gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
                if (dist < bestSafeCaptureDist) {
                    bestSafeCapture = i;
                    bestSafeCaptureDist = dist;
                }
            }
        }
        if (bestSafeCapture != -1) return bestSafeCapture;

        // Fallback: onveilige slagen (als er geen veilige slag is)
        int bestUnsafeCapture = -1;
        int bestUnsafeCaptureDist = INT_MAX;

        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].destroysPawn == None) continue;
            if (moves[i].destroysPawn == activePlayer) continue;

            int dist = (moves[i].prevBoardIndex == -1)
                ? INT_MAX
                : gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
            if (dist < bestUnsafeCaptureDist) {
                bestUnsafeCapture = i;
                bestUnsafeCaptureDist = dist;
            }
        }
        if (bestUnsafeCapture != -1) return bestUnsafeCapture;

        // ── Prioriteit 3: Bedreigde pion naar veiligheid verplaatsen ──
        // Als een pion bedreigd wordt, verplaats hem dan naar een veilige positie.
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type != MoveOnBoard) continue;
            if (moves[i].destroysPawn == activePlayer) continue;

            int prevPos = moves[i].prevBoardIndex;
            if (prevPos == -1) continue;

            if (isThreatened(gamestate, prevPos)) {
                if (moves[i].targetBoardIndex != -1 &&
                    !isThreatened(gamestate, moves[i].targetBoardIndex)) {
                    return i;
                }
            }
        }

        // ── Prioriteit 4: Bedreigde pion naar thuisbasis brengen (finishen) ──
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type != ReturnToBase) continue;
            int prevPos = moves[i].prevBoardIndex;
            if (prevPos != -1 && isThreatened(gamestate, prevPos)) {
                return i;
            }
        }

        // ── Prioriteit 5: Thuisbasis-voortgang (MoveInBase) ──
        // Pionnen die al in de thuisbasis zitten zo ver mogelijk naar voren.
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type == MoveInBase) {
                return i;
            }
        }

        // ── Prioriteit 6: Naar de thuisbasis brengen (niet bedreigd) ──
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type == ReturnToBase && moves[i].destroysPawn != activePlayer) {
                return i;
            }
        }

        // ── Prioriteit 7: Spreiding — minst ver gevorderde pion bewegen ──
        // Om voortgang gelijkmatig te verdelen, bewegen we de pion die het minst
        // ver is. Dit voorkomt dat we één pion "overbelasten" en de anderen
        // stilhouden, wat de kans op gevangen worden vergroot.
        int bestSpreadMove = -1;
        int bestSpreadDist = INT_MAX;

        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type != MoveOnBoard) continue;
            if (moves[i].destroysPawn == activePlayer) continue;

            int dist = (moves[i].prevBoardIndex == -1)
                ? INT_MAX
                : gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
            if (dist < bestSpreadDist) {
                bestSpreadMove = i;
                bestSpreadDist = dist;
            }
        }
        if (bestSpreadMove != -1) return bestSpreadMove;

        // ── Prioriteit 8: Nieuwe pion op het bord (fallback) ──
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
                return i;
            }
        }

        // ── Prioriteit 9: Geen zet ──
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type == NoMove) return i;
        }

        assert(false);
    }
};