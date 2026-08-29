class FelixStrategy : public Strategy {
public:
	FelixStrategy(int index) {
        strategyIndex = index;
		description = "felix's strategie";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, int diceRoll) override {

		int antwoord_index = -1;
		float antwoord_waarde = -1000000000;
		int n = max_players;

		vector<float> conversie(num_spaces + 5);
		conversie[0] = 0;
		for (int j = 1; j <= num_spaces; j++) {
			conversie[j] = num_spaces + pow(j, 1.3);
		}
		for (int j = num_spaces + 1; j < num_spaces + num_pawns + 1; j++) {
			if (num_pawns <= 4) {
				if (j == num_spaces + num_pawns - 1) {
					conversie[j] = num_spaces - 5 + pow(num_spaces, 1.3) + 10*num_spaces;
				}
				else {
					conversie[j] = num_spaces + pow(num_spaces, 1.3) + 10*num_spaces;
				}
			}
			else {
				conversie[j] = num_spaces + pow(num_spaces, 1.3) + j + 9*num_spaces;
			}
		}

		//Opslaan waar de pionnen van elke speler staan
		vector<vector<int>> pionnen_speler(n, vector<int>(0));

		//Opslaan welke spelers welke ID hebben in de backend
		vector<Player> players(n);
		for (int i = 0; i < n; i++) {
			players[i] = (activePlayer + i) % n;
		}

		//Opslaan welke speler welk begintpunt heeft
		vector<int> begin_punten(n);
		for (int i = 0; i < n; i++) {
			begin_punten[i] = gamestate.startIndex(players[i]);
		}

		//Uitvogelen waar alle pionnen staan ten opzichte van het startpunt van desbetreffende speler
		for (int i = 0; i < num_spaces; i++) {
			if (gamestate.boardState[i] != -1) {
				pionnen_speler[(gamestate.boardState[i] + n - activePlayer) % n].push_back((num_spaces + i - begin_punten[(gamestate.boardState[i] + n - activePlayer) % n]) % num_spaces);
			}
		}

		//Uitvogelen of er iets op de honken staat
		vector<vector<bool>> honken(n);
		for (int i = 0; i < n; i++) {
			honken[i] = gamestate.homeBaseFilled[players[i]];
		}

		//Uitvogelen of er pionnen in honken staan
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < num_pawns; j++) {
				if (honken[i][j]) {
					pionnen_speler[i].push_back(num_spaces + j);
				}
			}
		}

		//Uitvogelen of er pionnen op het kerkhof staan
		for (int i = 0; i < n; i++) {
			while (pionnen_speler[i].size() < num_pawns) {
				pionnen_speler[i].push_back(-1);
			}
		}

		for (int i = 0; i < moves.size(); i++) {
			int vorige_positie = -4*num_spaces;
			int volgende_positie = -4*num_spaces;

			//Berekenen welke zet er gedaan wordt
			if (moves[i].type == MoveOnBoard) {
				vorige_positie = (moves[i].prevBoardIndex + num_spaces - begin_punten[0]) % num_spaces;
				volgende_positie = (moves[i].targetBoardIndex + num_spaces - begin_punten[0]) % num_spaces;
			}
			if (moves[i].type == ReturnToBase) {
				vorige_positie = (moves[i].prevBoardIndex + num_spaces - begin_punten[0]) % num_spaces;
				volgende_positie = moves[i].targetHomeBaseIndex + num_spaces;
			}
			if (moves[i].type == AddToBoard) {
				vorige_positie = -1;
				volgende_positie = 0;
			}
			if (moves[i].type == MoveInBase) {
				vorige_positie = moves[i].prevHomeBaseIndex + num_spaces;
				volgende_positie = moves[i].targetHomeBaseIndex + num_spaces;
			}


			//Kijken en onthouden of er iets geslagen is
			bool veranderd = false;
			int speler = -1;
			int index = -1;
			int plek = -2;

			//Updaten dat er iets geslagen is
			if (moves[i].type == AddToBoard || moves[i].type == MoveOnBoard) {
				for (int k = 0; k < n; k++) {
					for (int j = 0; j < num_pawns; j++) {
						if (pionnen_speler[k][j] < num_spaces && pionnen_speler[k][j] >= 0) {
							if (volgende_positie == ((pionnen_speler[k][j] + 2*num_spaces + begin_punten[k] - begin_punten[0]) % num_spaces)) {
								plek = pionnen_speler[k][j];
								pionnen_speler[k][j] = -1;
								veranderd = true;
								speler = k;
								index = j;
								break;
							}
						}
					}
					if (veranderd) {
						break;
					}
				}
			}

			//Update de positie van eigen pion
			for (int j = 0; j < num_pawns; j++) {
				if (pionnen_speler[0][j] == vorige_positie) {
					pionnen_speler[0][j] = volgende_positie;
					break;
				}
			}

			//Evalueer de positie

			float waarde_van_positie = 0;
			for (int j = 0; j < num_pawns; j++) {
				int hoeveel_achter1 = 0;
				int hoeveel_achter2 = 0;
				if (pionnen_speler[0][j] < num_spaces && pionnen_speler[0][j] >= 0) {
					for (int m = 1; m <= 6; m++) {
						if (gamestate.boardState[(num_spaces + pionnen_speler[0][j] + begin_punten[0] - m) % num_spaces] != -1 && gamestate.boardState[(num_spaces + pionnen_speler[0][j] + begin_punten[0] - m) % num_spaces] != players[0]) {
							hoeveel_achter1++;
						}
					}
					for (int m = 7; m <= 10; m++) {
						if (gamestate.boardState[(num_spaces + pionnen_speler[0][j] + begin_punten[0] - m) % num_spaces] != -1 && gamestate.boardState[(num_spaces + pionnen_speler[0][j] + begin_punten[0] - m) % num_spaces] != players[0]) {
							hoeveel_achter2++;
						}
					}
				}
				waarde_van_positie += conversie[pionnen_speler[0][j] + 1] * pow(0.9, hoeveel_achter1) * pow(0.95, hoeveel_achter2);
			}

			float waarde_van_hoogste = 0;
			for (int k = 1; k < n; k++) {
				float tijdelijk = 0;
				for (int j = 0; j < num_pawns; j++) {
					int hoeveel_achter1 = 0;
					int hoeveel_achter2 = 0;
					if (pionnen_speler[k][j] < num_spaces && pionnen_speler[k][j] >= 0) {
						for (int m = 1; m <= 6; m++) {
							if (gamestate.boardState[(num_spaces + pionnen_speler[k][j] + begin_punten[k] - m) % num_spaces] != -1 && gamestate.boardState[(num_spaces + pionnen_speler[k][j] + begin_punten[k] - m) % num_spaces] != players[k]) {
								hoeveel_achter1++;
							}
						}
						for (int m = 7; m <= 10; m++) {
							if (gamestate.boardState[(num_spaces + pionnen_speler[k][j] + begin_punten[k] - m) % num_spaces] != -1 && gamestate.boardState[(num_spaces + pionnen_speler[k][j] + begin_punten[k] - m) % num_spaces] != players[k]) {
								hoeveel_achter2++;
							}
						}
					}
					tijdelijk += conversie[pionnen_speler[k][j] + 1] * pow(0.9, hoeveel_achter1) * pow(0.95, hoeveel_achter2);
				}
				//waarde_van_hoogste += tijdelijk*tijdelijk;
				waarde_van_hoogste = max(waarde_van_hoogste, tijdelijk);
			}
			//waarde_van_hoogste = waarde_van_hoogste / (max_players - 1);
			//waarde_van_hoogste = pow(waarde_van_hoogste, 0.5);
			waarde_van_positie -= 0.5*waarde_van_hoogste;

			if (waarde_van_positie > antwoord_waarde) {
				antwoord_waarde = waarde_van_positie;
				antwoord_index = i;
			}
			if (vorige_positie >= -1) {
				for (int k = 0; k < num_pawns; k++) {
					if (pionnen_speler[0][k] == volgende_positie) {
						pionnen_speler[0][k] = vorige_positie;
						break;
					}
				}
			}

			if (veranderd) {
				pionnen_speler[speler][index] = plek;
			}

		}

		return antwoord_index;
	}
};