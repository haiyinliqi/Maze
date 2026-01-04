#ifndef _MAZE_H_
#include<vector>
#include<set>
namespace maze {
	class Maze {
	protected:
		inline static int _xx[4] = { 0,0,-1,1 };
		inline static int _xy[4] = { -1,1,0,0 };
		std::vector<std::vector<int> > _fang;
		std::vector<std::vector<bool> > _vis;
		std::vector<std::vector<std::set<std::pair<int, int> > > > _edge;
		std::set<std::pair<int, int> > _way;
		std::pair<int, int> _now = { 1,1 };
		int _n, _m, _l;
		bool _help;
		void go(int f) noexcept;
		void dfs(const std::pair<int, int>& now) noexcept;
	public:
		Maze(int n, int m, int l, bool help = false) noexcept;
		void start() noexcept;
	};
}
#endif