#include <format>
#include <print>
#include <string>
#include <string_view>
#include <array>
#include <span>
#include <memory>
#include <algorithm>
#include <ranges>
#include <vector>
#include <fstream>

struct PuzzleResult {
	bool Result;
	std::string Output;
};

class Puzzle {
public:
	Puzzle(std::string_view PuzzleTitle) : Title(PuzzleTitle) {}
	~Puzzle() = default;

	virtual PuzzleResult PartOne() {
		return { false, "Not Implemented" };
	}

	virtual PuzzleResult PartTwo() {
		return { false, "Not Implemented" };
	}

	std::string_view GetTitle() const {
		return Title;
	}

protected:
	std::string Title;

	virtual bool ReadInput(std::string_view Path) {
		return false;
	};
};

class Day1 final : public  Puzzle {
public:
	Day1(std::string_view PuzzleTitle) : Puzzle(PuzzleTitle) {};
	~Day1() = default;

	PuzzleResult PartOne() override {
		PasswordDial<50, 100> Dial;

		if (!ReadInput("input/day1_test.txt")) {
			return { false, "Error in reading input text." };
		}

		int ZeroCount = 0;
		for (const int Move : Input) {
			if (Dial.Rotate(Move) == 0) {
				ZeroCount++;
			}
		}

		return { true, std::format("The password is {}", ZeroCount) };
	}

	PuzzleResult PartTwo() override {
		PasswordDial<50, 100> Dial;
		int ZeroCount = 0;

		for (const int Move : Input) {
			
			if (Dial.Rotate(Move) == 0) {
				ZeroCount++;
			}
		}

		return { true, std::format("The password is {}", ZeroCount) };
	}

protected:
	bool ReadInput(std::string_view InputPath) override {
		std::ifstream Stream;

		Stream.open(InputPath.data());

		if (!Stream || !Stream.is_open()) {
			return false;
		}

		while (!Stream.eof())
		{
			std::string Line;

			Stream >> Line;

			if (Line.empty()) {
				continue;
			}

			const std::string Num = Line.substr(1);

			if (Line.starts_with("L"))
			{
				Input.push_back(-std::stoi(Num));
			}
			else
			{
				Input.push_back(std::stoi(Num));
			}
		}

		return true;
	}

private:
	template <int Start, int Max>
	class PasswordDial final {
	public:
		int Rotate(const int Amount) {
			CurrentPosition = ((CurrentPosition + Amount) % Max + Max) % Max;
			return CurrentPosition;
		}

		void Reset() {
			CurrentPosition = Start;
		}

		int GetPosition() {
			return CurrentPosition;
		}

	private:
		int CurrentPosition = Start;
	};

	std::vector<int> Input;
};

int main() {
	std::vector<std::unique_ptr<Puzzle>> Puzzles;

	Puzzles.push_back(std::make_unique<Day1>("Day 1"));

	for (auto& P : Puzzles) {
		std::println("=== {} ===", P->GetTitle());
		std::println("Part One: {}", P->PartOne().Output);
		std::println("Part Two: {}", P->PartTwo().Output);
		std::println("----------");
	}

	return 0;
}
