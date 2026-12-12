#include <bits/stdc++.h>
#include "sched/scheduling.hpp"

using namespace std;

namespace sched {
namespace {

Time checked_add(Time a, Time b, const char* what) {
	if (b > numeric_limits<Time>::max() - a)
		throw overflow_error(string("overflow al sumar ") + what);
	return a + b;
}

struct machine {
	Time load{};
	uint64_t id{};
};

struct machine_order {
	bool operator()(const machine& a, const machine& b) const {
		if (a.load != b.load) return a.load > b.load;
		return a.id > b.id;
	}
};

Solution list_schedule(const Instance& a, bool lpt) {
	const size_t n = a.p.size();
	const auto q = static_cast<size_t>(min<uint64_t>(a.m, n));
	priority_queue <machine, vector <machine>, machine_order> pq;
	for (size_t i = 0; i < q; ++i) pq.push({0, i});

	vector <size_t> ord(n);
	for (size_t i = 0; i < n; ++i) ord[i] = i;
	if (lpt) {
		stable_sort(ord.begin(), ord.end(), [&](size_t l, size_t r) {
			if (a.p[l] != a.p[r])
				return a.p[l] > a.p[r];
			return l < r;
		});
	}

	Solution ans;
	ans.assignment.resize(n);
	for (const auto j : ord) {
		auto mac = pq.top();
		pq.pop();
		mac.load = checked_add(mac.load, a.p[j], "carga de máquina");
		ans.assignment[j] = mac.id;
		ans.cmax = max(ans.cmax, mac.load);
		pq.push(mac);
	}
	return ans;
}

struct vector_hash {
	size_t operator()(const vector <Time>& v) const noexcept {
		size_t seed = v.size();
		for (const auto x : v) {
			const auto h = hash<Time>{}(x);
			seed ^= h + static_cast<size_t>(0x9e3779b9U) + (seed << 6U) + (seed >> 2U);
		}
		return seed;
	}
};

struct dp_entry {
	vector <Time> load;
	size_t parent{};
	size_t mac{};
};

Solution dynamic_program(const Instance& a, bool rounded,
						 uint64_t eps_num, uint64_t eps_den) {
	const size_t n = a.p.size();
	if (a.m == 1) {
		Solution ans;
		ans.assignment.assign(n, 0);
		ans.cmax = a.sum;
		return ans;
	}
	if (a.m >= n) {
		Solution ans;
		ans.assignment.resize(n);
		for (size_t j = 0; j < n; ++j) ans.assignment[j] = j;
		ans.cmax = *max_element(a.p.begin(), a.p.end());
		return ans;
	}

	vector <Time> w = a.p;
	if (rounded) {
		const Time largest = *max_element(w.begin(), w.end());
		for (auto& p : w) {
			const auto base = static_cast<unsigned __int128>(p) * n;
			const auto wide_max = ~static_cast<unsigned __int128>(0);
			if (eps_den != 0 && base > wide_max / eps_den)
				throw overflow_error("cálculo de redondeo excede el rango interno de 128 bits");
			const unsigned __int128 numerator = base * eps_den;
			const unsigned __int128 denominator = static_cast<unsigned __int128>(largest) * eps_num;
			const auto q = numerator / denominator;
			if (q > numeric_limits<Time>::max())
				throw overflow_error("duración redondeada fuera de rango uint64");
			p = static_cast<Time>(q);
		}
	}

	vector <vector <dp_entry>> dp(n + 1);
	dp[0].push_back({vector <Time>(static_cast<size_t>(a.m - 1), 0), 0, 0});
	Time sum = 0;
	for (size_t j = 0; j < n; ++j) {
		sum = checked_add(sum, w[j], "carga redondeada");
		auto& next = dp[j + 1];
		unordered_map <vector <Time>, size_t, vector_hash> seen;
		for (size_t parent = 0; parent < dp[j].size(); ++parent) {
			const auto& old = dp[j][parent].load;
			for (size_t mac = 0; mac < static_cast<size_t>(a.m); ++mac) {
				auto load = old;
				if (mac + 1 < static_cast<size_t>(a.m))
					load[mac] = checked_add(load[mac], w[j], "estado de PD");
				const Time sum_exp = [&] {
					Time tot = 0;
					for (const auto x : load) tot = checked_add(tot, x, "estado de PD");
					return tot;
				}();
				if (sum_exp > sum) continue;
				const Time last_load = sum - sum_exp;
				if (last_load > sum) continue;
				const auto found = seen.find(load);
				if (found == seen.end()) {
					const auto index = next.size();
					seen.emplace(load, index);
					next.push_back({move(load), parent, mac});
				}
			}
		}
		if (next.empty()) throw logic_error("la PD perdió todos sus estados alcanzables");
	}

	size_t best = 0;
	Time best_value = numeric_limits<Time>::max();
	for (size_t i = 0; i < dp[n].size(); ++i) {
		Time max_exp = 0, sum_exp = 0;
		for (const auto load : dp[n][i].load) {
			max_exp = max(max_exp, load);
			sum_exp = checked_add(sum_exp, load, "estado final de PD");
		}
		const Time value = max(max_exp, sum - sum_exp);
		if (value < best_value) { best = i; best_value = value; }
	}
	vector <uint64_t> assignment(n);
	for (size_t layer = n; layer > 0; --layer) {
		const auto& entry = dp[layer][best];
		assignment[layer - 1] = entry.mac;
		best = entry.parent;
	}

	Solution ans{move(assignment), 0};
	vector <Time> load_org(static_cast<size_t>(a.m));
	for (size_t j = 0; j < n; ++j) {
		const auto mac = static_cast<size_t>(ans.assignment[j]);
		load_org[mac] = checked_add(load_org[mac], a.p[j], "carga reconstruida");
	}
	for (const auto load : load_org) ans.cmax = max(ans.cmax, load);
	const auto checked = verify(a, ans);
	if (!checked.valid) throw logic_error("la reconstrucción de PD no es factible: " + checked.message);
	ans.cmax = checked.cmax;
	return ans;
}

Solution branch_and_bound(const Instance& a) {
	const size_t n = a.p.size();
	Solution best = list_schedule(a, true);
	if (a.m == 1 || a.m >= n) return best;
	vector <size_t> ord(n);
	for (size_t i = 0; i < n; ++i) ord[i] = i;
	stable_sort(ord.begin(), ord.end(), [&](size_t l, size_t r) {
		if (a.p[l] != a.p[r])
			return a.p[l] > a.p[r];
		return l < r;
	});
	vector <Time> load;
	vector <uint64_t> cur(n);
	const Time lb = a.sum / a.m + (a.sum % a.m != 0);

	function<void(size_t, Time)> dfs = [&](size_t k, Time cur_max) {
		if (max(cur_max, lb) >= best.cmax) return;
		if (k == n) {
			best.cmax = cur_max;
			best.assignment = cur;
			return;
		}
		const auto j = ord[k];
		const Time pmax_rest = a.p[ord[k]];
		if (max({cur_max, lb, pmax_rest}) >= best.cmax) return;
		vector <Time> tried;
		for (size_t mac = 0; mac < load.size(); ++mac) {
			if (find(tried.begin(), tried.end(), load[mac]) != tried.end()) continue;
			tried.push_back(load[mac]);
			const Time next = checked_add(load[mac], a.p[j], "carga B&B");
			if (next >= best.cmax) continue;
			const Time old = load[mac];
			load[mac] = next;
			cur[j] = mac;
			dfs(k + 1, max(cur_max, next));
			load[mac] = old;
		}
		if (load.size() < a.m) {
			load.push_back(a.p[j]);
			cur[j] = load.size() - 1;
			dfs(k + 1, max(cur_max, a.p[j]));
			load.pop_back();
		}
	};
	dfs(0, 0);
	return best;
}

uint64_t parse_u64(string_view text, const char* label) {
	uint64_t value{};
	const auto ans = from_chars(text.data(), text.data() + text.size(), value);
	if (ans.ec != errc{} || ans.ptr != text.data() + text.size())
		throw invalid_argument(string("valor inválido para ") + label);
	return value;
}

} // namespace

Instance Instance::read(istream& in) {
	Instance ans;
	string machine_token, count_token;
	if (!(in >> machine_token >> count_token))
		throw invalid_argument("la instancia debe comenzar con: m n");
	ans.m = parse_u64(machine_token, "m");
	const auto count = parse_u64(count_token, "n");
	if (count > numeric_limits<size_t>::max())
		throw invalid_argument("n excede el rango direccionable");
	ans.p.resize(static_cast<size_t>(count));
	for (auto& p : ans.p) {
		string processing_time;
		if (!(in >> processing_time)) throw invalid_argument("faltan duraciones en la instancia");
		p = parse_u64(processing_time, "p_j");
		if (p == 0) throw invalid_argument("cada duración p_j debe ser un entero positivo");
		ans.sum = checked_add(ans.sum, p, "tiempo total de la instancia");
	}
	string extra;
	if (in >> extra) throw invalid_argument("hay datos sobrantes después de las duraciones");
	ans.validate();
	return ans;
}

void Instance::validate() const {
	if (m == 0) throw invalid_argument("m debe ser positivo");
	if (p.empty()) throw invalid_argument("n debe ser positivo");
	Time tot = 0;
	for (const auto x : p) {
		if (x == 0) throw invalid_argument("cada duración p_j debe ser un entero positivo");
		tot = checked_add(tot, x, "tiempo total de la instancia");
	}
	if (tot != sum) throw invalid_argument("suma total inconsistente");
}

Algorithm parse_algorithm(const string& op) {
	if (op == "ls") return Algorithm::ListScheduling;
	if (op == "lpt") return Algorithm::Lpt;
	if (op == "bnb") return Algorithm::BranchAndBound;
	if (op == "dp") return Algorithm::DynamicProgramming;
	if (op == "fptas") return Algorithm::Fptas;
	throw invalid_argument("algoritmo desconocido: " + op);
}

const char* algorithm_name(Algorithm algorithm) {
	switch (algorithm) {
	case Algorithm::ListScheduling: return "ls";
	case Algorithm::Lpt: return "lpt";
	case Algorithm::BranchAndBound: return "bnb";
	case Algorithm::DynamicProgramming: return "dp";
	case Algorithm::Fptas: return "fptas";
	}
	return "unknown";
}


Solution solve(const Instance& a, Algorithm alg,
			   uint64_t eps_num, uint64_t eps_den) {
	a.validate();
	switch (alg) {
	case Algorithm::ListScheduling: return list_schedule(a, false);
	case Algorithm::Lpt: return list_schedule(a, true);
	case Algorithm::BranchAndBound: return branch_and_bound(a);
	case Algorithm::DynamicProgramming: return dynamic_program(a, false, 1, 1);
	case Algorithm::Fptas:
		if (eps_num == 0 || eps_den == 0 || eps_num > eps_den)
			throw invalid_argument("epsilon debe ser una fracción en (0,1]");
		return dynamic_program(a, true, eps_num, eps_den);
	}
	throw logic_error("algoritmo no implementado");
}


Verification verify(const Instance& a, const Solution& sol) {
	try { a.validate(); }
	catch (const exception& e) { return {false, 0, e.what()}; }
	if (sol.assignment.size() != a.p.size())
		return {false, 0, "la asignación no contiene exactamente una máquina por trabajo"};
	map<uint64_t, Time> loads;
	try {
		for (size_t j = 0; j < sol.assignment.size(); ++j) {
			const auto mac = sol.assignment[j];
			if (mac >= a.m) return {false, 0, "identificador de máquina fuera del rango 1..m"};
			auto& cur_load = loads[mac];
			cur_load = checked_add(cur_load, a.p[j], "verificación de carga");
		}
	} catch (const exception& e) { return {false, 0, e.what()}; }
	Time cmax = 0;
	for (const auto& [mac, cur_load] : loads) { (void)mac; cmax = max(cmax, cur_load); }
	if (cmax != sol.cmax) return {false, cmax, "makespan declarado no coincide con las cargas"};
	return {true, cmax, "asignación factible"};
}

void write_solution(ostream& out, const Solution& sol, Algorithm alg) {
	out << "algorithm=" << algorithm_name(alg) << '\n'
		<< "makespan=" << sol.cmax << '\n' << "assignment=";
	for (size_t j = 0; j < sol.assignment.size(); ++j) {
		if (j) out << ',';
		out << (sol.assignment[j] + 1);
	}
	out << '\n';
}

Solution read_solution(istream& in, size_t n) {
	string line;
	Solution ans;
	bool has_assignment = false, has_makespan = false;
	while (getline(in, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (line.rfind("makespan=", 0) == 0) {
			ans.cmax = parse_u64(string_view(line).substr(9), "makespan");
			has_makespan = true;
		} else if (line.rfind("assignment=", 0) == 0) {
			string_view values(line.data() + 11, line.size() - 11);
			size_t begin = 0;
			while (begin <= values.size()) {
				const auto comma = values.find(',', begin);
				const auto end = comma == string_view::npos ? values.size() : comma;
				const auto mac = parse_u64(values.substr(begin, end - begin), "asignación");
				if (mac == 0) throw invalid_argument("los identificadores de máquina empiezan en 1");
				ans.assignment.push_back(mac - 1);
				if (comma == string_view::npos) break;
				begin = comma + 1;
			}
			has_assignment = true;
		}
	}
	if (!has_assignment || !has_makespan) throw invalid_argument("solución sin makespan o asignación");
	if (ans.assignment.size() != n) throw invalid_argument("cantidad de asignaciones distinta de n");
	return ans;
}

} // namespace sched
