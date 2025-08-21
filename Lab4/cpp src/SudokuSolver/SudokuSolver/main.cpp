#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <unordered_set>
#include <functional>
#include <chrono>

using namespace std::chrono;

struct uvec2 {
	unsigned int x;
	unsigned int y;

	bool operator==(const uvec2& other) {
		return x == other.x && y == other.y;
  }
};

auto rd = std::random_device{};
auto rng = std::default_random_engine{ rd() };
std::uniform_real_distribution<double> distribution(0.0, 1.0);

void LoadBoardFromFile(const std::string& fileName, std::vector<std::vector<char>>& board) {
	std::ifstream inFile(fileName);
	
	std::string line;

	int lineNum = 0;

	while (std::getline(inFile, line) && lineNum < 9) {
		for (int i = 0; i < 9; i++)
			board[lineNum][i] = line[i];

		lineNum++;
	}
	inFile.close();
}

std::vector<uvec2> FillSudokuRandomly(std::vector<std::vector<char>>& board) {
	std::vector<uvec2> guessed;
	
	unsigned int rowInd = 0;

	for (auto& row : board) {
		unsigned int colInd = 0;
		std::vector<char> vals{ '1','2','3','4','5','6','7','8','9' };

		for (const auto& val : row)
			if (val != 'x')
				vals.erase(std::find(vals.begin(), vals.end(), val));

		std::shuffle(std::begin(vals), std::end(vals), rng);
		int i = 0;
		for (auto& val : row) {
			if (val == 'x') {
				val = vals[i];
				i++;
				guessed.push_back({ colInd, rowInd });
			}
			colInd++;
		}
		rowInd++;
	}

	return guessed;
}

unsigned int NumOfErrors(const std::vector<std::vector<char>>& board) {
	unsigned int errorsCount = 0;
	
	// colums
	for (int i = 0; i < 9; ++i) {
		std::unordered_set<char> used;
		for (auto& row : board) {
			if (used.find(row[i]) == used.end()) used.insert(row[i]);
			else errorsCount++;
		}
	}

	// squares
	for (int offY = 0; offY < 9; offY += 3) {
		for (int offX = 0; offX < 9; offX += 3) {
			std::unordered_set<char> used;
			for (int i = 0; i < 3; ++i) {
				for (int j = 0; j < 3; ++j) {
					if (used.find(board[offY+i][offX+j]) == used.end()) used.insert(board[offY + i][offX + j]);
					else errorsCount++;
				}
			}
		}
	}
	return errorsCount;
}

std::pair<uvec2, uvec2> RandomPointsToSwap(const std::vector<uvec2>& guessed, const std::vector<std::vector<char>>& board) {
	unsigned int p1 = rng() % guessed.size();
	unsigned int p2 = rng() % guessed.size();

	while (guessed[p1].y != guessed[p2].y) {
		p1 = rng() % guessed.size();
		p2 = rng() % guessed.size();
	}

	return { guessed[p1], guessed[p2] };
}

double TFunc(double T) {
	return 0.999 * T;
}

std::vector<double> times;
std::vector<unsigned int> ops;
std::vector<unsigned int> emp;

void SolveBoard(const std::string& filename, const std::string& filenameResult, std::vector<std::vector<char>>& board, double T0 = 1.0, std::function<double(double)> Tfunction = TFunc) {
	LoadBoardFromFile(filename, board);
	std::vector<uvec2> guessed = FillSudokuRandomly(board);
	emp.push_back(guessed.size());

	auto start = high_resolution_clock::now();

	double T = T0;
	int currErr = NumOfErrors(board);

	std::vector<unsigned int> vals;
	unsigned int numOfOps = 0;

	while (currErr > 0) {
		T = TFunc(T);
		if (T < 0.01) {
			T = T0/2.0;
		}

		for (int i = 0; i < 8; ++i) {
			numOfOps++;
			const auto& [p1, p2] = RandomPointsToSwap(guessed, board);
			char temp = board[p1.y][p1.x];
			board[p1.y][p1.x] = board[p2.y][p2.x];
			board[p2.y][p2.x] = temp;

			int newErr = NumOfErrors(board);

			if (newErr < currErr) {
				currErr = newErr;
			}
			else {
				if (distribution(rng) < exp((currErr - newErr) / T)) {
					currErr = newErr;
				}
				else {
					char temp = board[p1.y][p1.x];
					board[p1.y][p1.x] = board[p2.y][p2.x];
					board[p2.y][p2.x] = temp;
				}
			}
			vals.push_back(currErr);
			if (currErr == 0) break;
		}
	}
	int rowI = 0;
	for (const auto& row : board) {
		int colI = 0;
		for (const auto& element : row) {
			if (std::find(guessed.begin(), guessed.end(), uvec2(colI, rowI)) == std::end(guessed)) std::cout << "\x1B[30;42m" << element << "\033[0m" << " ";
			else std::cout << "x ";
			colI++;
		}
		colI = 0;
		std::cout << "\t";
		for (const auto& element : row) {
			if (std::find(guessed.begin(), guessed.end(), uvec2(colI, rowI)) == std::end(guessed)) std::cout << "\x1B[30;42m" << element << "\033[0m" << " ";
			else std::cout << "\x1B[32m" << element << "\033[0m" << " ";
			colI++;
		}
		rowI++;
		std::cout << "\n";
	}


	std::cout << "\nInitial count of empty fields: " << guessed.size() << "\n";
	std::cout << "Num of operations: " << numOfOps << "\n";

	auto stop = high_resolution_clock::now();
	auto duration = duration_cast<milliseconds>(stop - start);
	std::cout << "Time elapsed [s]: " << (double)duration.count()/1000.0 << "\n";

	times.push_back((double)duration.count() / 1000.0);
	ops.push_back(numOfOps);

	std::ofstream out(filenameResult);
	std::ostream_iterator<unsigned int> output_iterator(out, "\n");
	std::copy(vals.begin(), vals.end(), output_iterator);
	out.close();

	std::cout << "Saved error values to: " + filenameResult << "\n";
	std::cout << "_________________________________________\n\n";
}

int main() {
	std::string choice;
	std::cout << "Podaj sciezke do pliku z sudoku do rozwiazania lub RUN_TESTS, aby uruchomic wszystkie testy: ";
	std::cin >> choice;

	std::vector<std::vector<char>> board;
	for (int i = 0; i < 9; ++i) board.push_back(std::vector<char>(9));

	if (choice == "RUN_TESTS") {

		for (int i = 1; i <= 30; ++i) {
			SolveBoard("boards/" + std::to_string(i) + ".txt", "res/" + std::to_string(i) + ".txt", board, 3);
		}
	}
	else {
		SolveBoard(choice, "res/" + choice, board, 3);
	}

	std::ofstream out("ops_times.txt");
	for (int i = 0; i < ops.size(); ++i) {
		out << emp[i] << " " << ops[i] << " " << times[i] << "\n";
	}
	out.close();
	std::cin.get();
	std::cin.get();
}