#include "pch.h"
#include "IslandMgr.h"


#pragma region public
IslandMgr::IslandMgr(int threadCnt)
{
	for (int i = 0; i < threadCnt; ++i)
		_workers.push_back(std::thread([this]() { this->tMain(); }));
}
IslandMgr::~IslandMgr()
{
	_running = false;
	_cv.notify_all();
	for (int i = 0; i < _workers.size(); ++i)
		_workers[i].join();
}
void IslandMgr::merge(int id1, int id2)
{
}
#pragma endregion




#pragma region private
void IslandMgr::tMain()
{
	int id;

	while (_running)
	{
		{
			std::unique_lock<std::mutex> lock(_mtx);
			_cv.wait(lock, [this]() { return !_q.empty() || !_running; });
			if (!_running)
				return;
			id = _q.front();
			_q.pop();
		}

		// TODO : simulation island or narrow-phase
	}
}
#pragma endregion