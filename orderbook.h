#pragma once
#include <map>
#include <vector>
#include "datatypes.h"
#include <mutex>
#include <condition_variable>
#include <shared_mutex>
#include "logs.h"





class OrderBook
{
private:
	mutable std::shared_mutex sharedMut;
	std::map<double, int> bids;
	std::map<double, int> asks;
	bool buyLimitFound{ false };
	bool sellLimitFound{ false };
	SharedData& m_SharedData;
public:

	//Constructor
	OrderBook(SharedData& sharedData);


	//New
	std::map<double, int>& get_bids();
	std::map<double, int>& get_asks();

	FillResult update_bids(UserOrder&);
	FillResult update_asks(UserOrder&);

	FillResult add_limitOrders(UserOrder&);

	double get_best_bid();
	double get_best_ask();

	//

	void update_orderbook(Side side, Action action, double price, int quantity, int unique_id, logOrderBook& logOB);
		
	void layoutBids();
	void layoutAsks();
	

	void addManuallyToAsks(double price, int quantity);
	void addManuallyToBids(double price, int quantity);
	bool empty() const;
};