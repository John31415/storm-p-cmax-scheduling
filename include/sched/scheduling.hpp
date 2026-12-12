#pragma once
#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <vector>

namespace sched {

using Time = std::uint64_t;

struct Instance {
	std::uint64_t m{};
	std::vector<Time> p;
	Time sum{};

	static Instance read(std::istream& in);
	void validate() const;
};

struct Solution {
	std::vector<std::uint64_t> assignment; // zero-based machine identifiers
	Time cmax{};
};

struct Verification {
	bool valid{};
	Time cmax{};
	std::string message;
};

enum class Algorithm { ListScheduling, Lpt, BranchAndBound, DynamicProgramming, Fptas };

Algorithm parse_algorithm(const std::string& op);
const char* algorithm_name(Algorithm algorithm);
Solution solve(const Instance& a, Algorithm alg,
			   std::uint64_t eps_num = 1,
			   std::uint64_t eps_den = 10);
Verification verify(const Instance& a, const Solution& sol);
void write_solution(std::ostream& out, const Solution& sol, Algorithm alg);
Solution read_solution(std::istream& in, std::size_t n);

} // namespace sched
