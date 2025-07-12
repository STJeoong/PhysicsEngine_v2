#pragma once
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "FastQueue.h"

class IslandMgr
{
public:
	IslandMgr(int threadCnt);
	~IslandMgr();
	void merge(int id1, int id2);
private:
	void tMain();

	bool _running = true;
	std::vector<std::thread> _workers;
	FastQueue<int> _q;
	std::mutex _mtx;
	std::condition_variable _cv;
};