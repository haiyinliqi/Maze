#include"Maze.h"
#include<graphics.h>
#include<stack>
#include<random>
namespace maze{
	void Maze::go(int f) noexcept {
		setlinecolor(RGB(255, 255, 255));
		setfillcolor(RGB(255, 255, 255));
		fillrectangle(_now.first * _l - _l + 1, _now.second * _l - _l + 1, _now.first * _l - 1, _now.second * _l - 1);
		if (_edge[_now.first][_now.second].find({ _now.first + _xx[f],_now.second + _xy[f] }) != _edge[_now.first][_now.second].end()) {
			_now.first += _xx[f];
			_now.second += _xy[f];
		}
		else {
			_now.first = _now.second = 1;
		}
		setlinecolor(RGB(255, 0, 0));
		setfillcolor(RGB(255, 0, 0));
		fillrectangle(_now.first * _l - _l + 1, _now.second * _l - _l + 1, _now.first * _l - 1, _now.second * _l - 1);
	}
	void Maze::dfs(const std::pair<int, int>& now) noexcept {
		_vis[now.first][now.second] = true;
		for (int i = 0; i < 4; i++) {
			if (_edge[now.first][now.second].find({ now.first + _xx[i],now.second + _xy[i] }) == _edge[now.first][now.second].end()) {
				continue;
			}
			if (_vis[now.first + _xx[i]][now.second + _xy[i]]) {
				continue;
			}
			_fang[now.first + _xx[i]][now.second + _xy[i]] = i ^ 1;
			dfs({ now.first + _xx[i],now.second + _xy[i] });
		}
	}
	Maze::Maze(int n, int m, int l, bool help) noexcept :
		_n(n), _m(m), _l(l), _help(help),
		_fang(n + 2, std::vector<int>(m + 2)),
		_edge(n + 2, std::vector<std::set<std::pair<int, int> > >(m + 2)),
		_vis(n + 2, std::vector<bool>(m + 2)) {
		struct _Node {
			int __i, __j, __k, __f;
			std::vector<int> __c;
		};
		for (int i = 1; i <= _n; i++) {
			_vis[i][0] = _vis[i][_m + 1] = true;
		}
		for (int i = 1; i <= _m; i++) {
			_vis[0][i] = _vis[_n + 1][i] = true;
		}
		std::random_device rd;
		std::mt19937_64 gen(rd());
		std::normal_distribution<double> dis(10, 3);
		std::vector<std::stack<_Node> > s(1);
		std::vector<int> c = { 0,1,2,3 };
		std::shuffle(c.begin(), c.end(), gen);
		s[0].push({ 1,1,0,0,c });
		_vis[1][1] = true;
		for (int p = 0, cnt = 1; cnt != 0; (++p) %= s.size()) {
			if (s[p].empty()) {
				continue;
			}
			int mod = dis(gen);
			if (mod < 1) {
				mod = 1;
			}
			if (s[p].top().__f % mod == 0) {
				int i = s[p].top().__i;
				int j = s[p].top().__j;
				std::vector<int> c = s[p].top().__c;
				s[p].pop();
				bool fir = true;
				for (int l : c) {
					if (_vis[i + _xx[l]][j + _xy[l]]) {
						continue;
					}
					_edge[i][j].emplace(i + _xx[l], j + _xy[l]);
					_edge[i + _xx[l]][j + _xy[l]].emplace(i, j);
					_vis[i + _xx[l]][j + _xy[l]] = true;
					std::shuffle(c.begin(), c.end(), gen);
					if (fir) {
						s[p].push({ i + _xx[l],j + _xy[l],0,1,c });
						fir = false;
					}
					else {
						cnt++;
						s.emplace_back();
						s.back().push({ i + _xx[l],j + _xy[l],0,1,c });
					}
				}
				if (s[p].empty()) {
					cnt--;
				}
				continue;
			}
			if (s[p].top().__k == 4) {
				s[p].pop();
				if (s[p].empty()) {
					cnt--;
				}
				continue;
			}
			if (_vis[s[p].top().__i + _xx[s[p].top().__c[s[p].top().__k]]][s[p].top().__j + _xy[s[p].top().__c[s[p].top().__k]]]) {
				s[p].top().__k++;
				continue;
			}
			_edge[s[p].top().__i][s[p].top().__j].emplace(s[p].top().__i + _xx[s[p].top().__c[s[p].top().__k]], s[p].top().__j + _xy[s[p].top().__c[s[p].top().__k]]);
			_edge[s[p].top().__i + _xx[s[p].top().__c[s[p].top().__k]]][s[p].top().__j + _xy[s[p].top().__c[s[p].top().__k]]].emplace(s[p].top().__i, s[p].top().__j);
			_vis[s[p].top().__i + _xx[s[p].top().__c[s[p].top().__k]]][s[p].top().__j + _xy[s[p].top().__c[s[p].top().__k]]] = true;
			std::shuffle(c.begin(), c.end(), gen);
			s[p].push({ s[p].top().__i + _xx[s[p].top().__c[s[p].top().__k]], s[p].top().__j + _xy[s[p].top().__c[s[p].top().__k]], 0, s[p].top().__f + 1, c });
		}
		for (int i = 1; i <= _n; i++) {
			for (int j = 1; j <= _m; j++) {
				_vis[i][j] = false;
			}
		}
		for (int i = 1; i <= _n; i++) {
			_vis[i][0] = _vis[i][_m + 1] = true;
		}
		for (int i = 1; i <= _m; i++) {
			_vis[0][i] = _vis[_n + 1][i] = true;
		}
		dfs({ _n,_m });
	}
	void Maze::start() noexcept {
		initgraph(_l * _n + 1, _l * _m + 1);
		setfillcolor(RGB(255, 255, 255));
		for (int i = 0; i < _n; i++) {
			for (int j = 0; j < _m; j++) {
				fillrectangle(i * _l + 1, j * _l + 1, i * _l + _l - 1, j * _l + _l - 1);
				for (auto& k : _edge[i + 1][j + 1]) {
					fillrectangle((i * _l + k.first * _l - _l) / 2 + 1, (j * _l + k.second * _l - _l) / 2 + 1, (i * _l + k.first * _l - _l) / 2 + _l - 1, (j * _l + k.second * _l - _l) / 2 + _l - 1);
				}
			}
		}
		setlinecolor(RGB(255, 0, 0));
		setfillcolor(RGB(255, 0, 0));
		fillrectangle(1, 1, _l - 1, _l - 1);
		setlinecolor(RGB(0, 255, 0));
		setfillcolor(RGB(0, 255, 0));
		fillrectangle(_n * _l - _l + 1, _m * _l - _l + 1, _n * _l - 1, _m * _l - 1);
		_way.clear();
		_way.emplace(_now.first, _now.second);
		_now.first = _now.second = 1;
		ExMessage msg;
		while (true) {
			if (peekmessage(&msg)) {
				if (msg.message == WM_CLOSE) {
					break;
				}
			}
			bool flag = false;
			if (GetAsyncKeyState('W') & 0x8000) {
				flag = true;
				go(0);
			}
			if (GetAsyncKeyState('A') & 0x8000) {
				flag = true;
				go(2);
			}
			if (GetAsyncKeyState('S') & 0x8000) {
				flag = true;
				go(1);
			}
			if (GetAsyncKeyState('D') & 0x8000) {
				flag = true;
				go(3);
			}
			if (_help && (GetAsyncKeyState('H') & 0x8000)) {
				flag = true;
				go(_fang[_now.first][_now.second]);
			}
			if (_now.first == _n && _now.second == _m) {
				for (int i = 0; i < 5; i++) {
					setlinecolor(RGB(255, 255, 255));
					setfillcolor(RGB(255, 255, 255));
					fillrectangle(0, 0, _n * _l, _m * _l);
					Sleep(100);
					setlinecolor(RGB(255, 0, 0));
					setfillcolor(RGB(255, 0, 0));
					fillrectangle(0, 0, _n * _l, _m * _l);
					Sleep(100);
				}
				closegraph();
				break;
			}
			if (flag)Sleep(150);
		}
	}
}