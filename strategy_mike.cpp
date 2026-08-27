
class MikeStrategy : public Strategy {
    public:
    MikeStrategy(int index){
        strategyIndex = index;
        description = "simpel, maar effectief";
    };
    
    public:
    int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, int diceRoll) override {
        // Prioritize moving into the base
        // Among those, choose the pawn closest to the start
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
        if (bestReturnMove != -1) return bestReturnMove;
        
        // Prioritize adding a pawn to the board
        for (int i = 0; i < moves.size(); ++i) if (moves[i].type == AddToBoard) return i;
        
        // Prioritize moves that destroy a pawn
        // Among those, choose the pawn furthest from the start
        int bestDestroyMove = -1;
        int bestDestroyDistance = -1;
        for (int i = 0; i < moves.size(); ++i){
            if (moves[i].destroysPawn != None){
                int distance = gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
                if (distance > bestDestroyDistance){
                    bestDestroyMove = i;
                    bestDestroyDistance = distance;
                }
            }
        }
        if (bestDestroyMove != -1) return bestDestroyMove;
        
        // Prioritize making way for adding pawns to the board if there are still pawns in stock
        int myStartIndex = gamestate.startIndex(activePlayer);
        if (gamestate.playerPawnsInStock[activePlayer] >= 1 && gamestate.boardState[myStartIndex] == activePlayer)
            for (int i = 0; i < moves.size(); ++i) if (moves[i].prevBoardIndex == myStartIndex) return i;
        
        // Prioritize moving furthest pawn
        int bestMove = -1;
        int bestDistance = -1;
        for (int i = 0; i < moves.size(); ++i) if (moves[i].type != MoveInBase){
            int distance = gamestate.distanceFromStart(activePlayer, moves[i].prevBoardIndex);
            if (distance > bestDistance) {
                bestMove = i;
                bestDistance = distance;
            }
        }
        if (bestMove != -1) return bestMove;
        
        // Pick random base move
        uniform_int_distribution<int> strat(0, moves.size() - 1);
        return strat(gen);
    }
};
