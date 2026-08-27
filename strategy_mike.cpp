
class MikeStrategy : public Strategy {
    public:
    MikeStrategy(int index){
        strategyIndex = index;
        description = "simpel, maar effectief";
    };
    
    public:
    int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, int diceRoll) override {
        // Prioritize moving into the base
        int bestReturnMove = -1;
        int bestReturnDistance = num_spaces;
        for (int i = 0; i < moves.size(); ++i){
            if (moves[i].type == ReturnToBase){
                int distance = gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
                if (distance < bestReturnDistance) {
                    bestReturnMove = i;
                    bestReturnDistance = distance;
                }
            }
        }
        if (bestReturnMove != -1)
            return bestReturnMove;
        
        // Prioritize hitting a pawn close to its base
        int bestDestroyMove = -1;
        int bestDestroyDistance = num_spaces + 1;
        for (int i = 0; i < moves.size(); ++i) if (moves[i].destroysPawn != None && moves[i].destroysPawn != activePlayer){
            Player victim = moves[i].destroysPawn;
            int victimDistance = num_spaces - gamestate.distanceFromStart(victim, moves[i].targetBoardIndex);
            if (victimDistance < bestDestroyDistance){
                bestDestroyMove = i;
                bestDestroyDistance = victimDistance;
            }
        }
        if (bestDestroyMove != -1 && bestDestroyDistance <= spaces_per_player)
            return bestDestroyMove;
        
        // Prioritize adding a pawn to the board if at most one pawn is on the board
        int numberOfPawnsOnBoard = 0;
        for (int i = 0; i < num_spaces; ++i)
            if (gamestate.boardState[i] == activePlayer)
                ++numberOfPawnsOnBoard;
        if (numberOfPawnsOnBoard <= 1)
            for (int i = 0; i < moves.size(); ++i)
                if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer)
                    return i;
        
        // Prioritize hitting a pawn that is over half way
        if (bestDestroyMove != -1 && bestDestroyDistance <= num_spaces / 2)
            return bestDestroyMove;
        
        // Prioritize moving furthest pawn if it is close to its base
        int bestMove = -1;
        int bestDistance = -1;
        for (int i = 0; i < moves.size(); ++i) if (moves[i].type != MoveInBase && moves[i].destroysPawn != activePlayer){
            int distance = gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
            if (distance > bestDistance) {
                bestMove = i;
                bestDistance = distance;
            }
        }
        if (bestMove != -1 && bestDistance >= num_spaces - spaces_per_player)
            return bestMove;
        
        // Prioritize hitting any pawn
        if (bestDestroyMove != -1)
            return bestDestroyMove;
        
        // Prioritize moving furthest pawn if it is over half way
        if (bestMove != -1 && bestDistance >= num_spaces / 2)
            return bestMove;
        
        // Prioritize adding a pawn to the board
        for (int i = 0; i < moves.size(); ++i)
            if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer)
                return i;
        
        // Prioritize making way for adding pawns to the board if there are still pawns in stock
        int myStartIndex = gamestate.startIndex(activePlayer);
        if (gamestate.playerPawnsInStock[activePlayer] >= 1 && gamestate.boardState[myStartIndex] == activePlayer)
            for (int i = 0; i < moves.size(); ++i)
                if (moves[i].prevBoardIndex == myStartIndex && moves[i].destroysPawn != activePlayer)
                    return i;
        
        // Prioritize moving furthest pawn
        if (bestMove != -1)
            return bestMove;
        
        // Prioritize not moving
        for (int i = 0; i < moves.size(); ++i)
            if (moves[i].type == NoMove)
                return i;
        
        assert(false);
    }
};
