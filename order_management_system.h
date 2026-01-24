#pragma once
#include <iostream>
#include "datatypes.h"
#include "marketsimulation.h"
#include "match_engine.h"
#include "user_account.h"


class OrderManagementSystem
{
private:
	std::vector<UserOrder> activeOrdersQueue;
	std::vector<UserOrder> pendingLists;
	std::vector<UserOrder> doneDeals;
public:
	void update_activeQueue(UserOrder&, TradingAccount&, MatchEngine&, OrderBook&);

	std::vector<UserOrder> get_pendingLists();

	void update_pendingLists(FillResult&);

	void layout_queue();

	void layout_doneDeals();
};
