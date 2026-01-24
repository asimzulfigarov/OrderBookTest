#pragma once


#include <vector>
#include <mutex>
#include <shared_mutex>
#include "datatypes.h"

class logOrderBook
{
private:
	std::vector<Order> ordersAccount;
	std::mutex mut;
	std::shared_mutex sharedMut;

public:

	void update_logOrderBook(Side side, Action action, double price, int quantity, int unique_id, std::chrono::system_clock::time_point timestamp);

	void layoutLogOB();
};
