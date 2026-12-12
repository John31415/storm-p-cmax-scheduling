#include <bits/stdc++.h>
#include "sched/scheduling.hpp"

using namespace std;

namespace {
uint64_t parse_u64(const string& x, const char* op) {
	uint64_t value{};
	auto ans = from_chars(x.data(), x.data() + x.size(), value);
	if (ans.ec != errc{} || ans.ptr != x.data() + x.size())
		throw invalid_argument(string("valor inválido para ") + op);
	return value;
}

void usage(ostream& out) {
	out << "Uso:\n"
		<< "  storm-sched solve --algorithm ls|lpt|bnb|dp|fptas [--epsilon a/b] --input ARCHIVO\n"
		<< "  storm-sched verify --input ARCHIVO --solution ARCHIVO\n"
		<< "Use '-' para leer instancia/solución desde stdin.\n";
}
}

int32_t main(int32_t argc, char** argv)
{
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	try {
		if (argc < 2) { usage(cerr); return 2; }
		string cmd = argv[1];
		string alg_text, ipath, spath, eps_text = "1/10";
		for (int i = 2; i < argc; i++) {
			string op = argv[i];
			if (i + 1 >= argc) throw invalid_argument("falta valor para " + op);
			string val = argv[++i];
			if (op == "--algorithm") alg_text = val;
			else if (op == "--input") ipath = val;
			else if (op == "--solution") spath = val;
			else if (op == "--epsilon") eps_text = val;
			else throw invalid_argument("opción desconocida: " + op);
		}
		if (ipath.empty()) throw invalid_argument("se requiere --input");
		ifstream fin;
		istream* in = &cin;
		if (ipath != "-") {
			fin.open(ipath);
			if (!fin) throw runtime_error("no se pudo abrir la instancia: " + ipath);
			in = &fin;
		}
		const auto a = sched::Instance::read(*in);

		if (cmd == "solve") {
			if (alg_text.empty()) throw invalid_argument("se requiere --algorithm");
			auto alg = sched::parse_algorithm(alg_text);
			uint64_t eps_num = 1, eps_den = 10;
			auto slash = eps_text.find('/');
			if (slash == string::npos) throw invalid_argument("epsilon debe escribirse a/b");
			eps_num = parse_u64(eps_text.substr(0, slash), "epsilon");
			eps_den = parse_u64(eps_text.substr(slash + 1), "epsilon");
			auto ans = sched::solve(a, alg, eps_num, eps_den);
			auto ver = sched::verify(a, ans);
			if (!ver.valid) throw logic_error("el verificador rechazó la solución: " + ver.message);
			sched::write_solution(cout, ans, alg);
			cout << "valid=true\n";
		} else if (cmd == "verify") {
			if (spath.empty()) throw invalid_argument("se requiere --solution");
			ifstream fsol;
			istream* sol_in = &cin;
			if (spath != "-") {
				fsol.open(spath);
				if (!fsol) throw runtime_error("no se pudo abrir la solución: " + spath);
				sol_in = &fsol;
			}
			auto ans = sched::read_solution(*sol_in, a.p.size());
			auto ver = sched::verify(a, ans);
			cout << "valid=" << (ver.valid ? "true" : "false") << '\n'
				<< "makespan=" << ver.cmax << '\n'
				<< "message=" << ver.message << '\n';
			return ver.valid ? 0 : 1;
		} else {
			usage(cerr);
			throw invalid_argument("comando desconocido: " + cmd);
		}
		return 0;
	} catch (const exception& e) {
		cerr << "error: " << e.what() << '\n';
		return 2;
	}
}
