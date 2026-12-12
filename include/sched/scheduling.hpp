#pragma once
#include <bits/stdc++.h>
#define int long long
#define par pair<int,int>
#define f first
#define s second
#define ld long double
#define ull unsigned long long
#define st short int
#define int128 __int128_t
#define all(v) v.begin(),v.end()
#define rall(v) v.rbegin(),v.rend()
#define sz(v) (int)v.size()
#define vi vector <int>
#define vvi vector <vi>
#define vp vector <par>
#define vvp vector <vp>

using namespace std;

namespace sched {

using Time = uint64_t;

struct Instance {
	uint64_t m{};
	vector <Time> p;
	Time sum{};

	static Instance read(istream& in);
	void validate() const;
};

struct Solution {
	vector <uint64_t> assignment; // zero-based machine identifiers
	Time cmax{};
};

struct Verification {
	bool valid{};
	Time cmax{};
	string message;
};

enum class Algorithm { ListScheduling, Lpt, BranchAndBound, DynamicProgramming, Fptas };

Algorithm parse_algorithm(const string& op);
const char* algorithm_name(Algorithm algorithm);
Solution solve(const Instance& a, Algorithm alg,
			   uint64_t eps_num = 1,
			   uint64_t eps_den = 10);
Verification verify(const Instance& a, const Solution& sol);
void write_solution(ostream& out, const Solution& sol, Algorithm alg);
Solution read_solution(istream& in, size_t n);

} // namespace sched
