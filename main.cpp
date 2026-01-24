#include <iostream>
#include <vector>
#include <thread>
#include "orderbook.h"
#include "datatypes.h"
#include "marketsimulation.h"
#include "order_management_system.h"
#include "match_engine.h"
#include "user_account.h"




int main()
{
	TradingAccount tradingAccount(10000);
	SharedData sharedData;
	OrderBook orderBook(sharedData);
	OrderManagementSystem OMS;
	logOrderBook logOB;
	MatchEngine matchEngine(OMS, orderBook, sharedData);
	
	
	std::vector<std::thread> threads(8);

	for (int i = 0; i < 8; i++)
	{
		threads[i] = std::thread(market_data_feed, std::ref(orderBook), i, std::ref(logOB));
	}


	for (int i = 0; i < 8; i++)
	{
		threads[i].join();
	}

	std::cout << "\n\n\n";
	std::cout << "Layout asks: " << std::endl;
	orderBook.layoutAsks();
	std::cout << "\n\n\n";
	std::cout << "Layout bids: " << std::endl;
	orderBook.layoutBids();
	std::cout << "\n\n\n";


	
	UserOrder order1(Action::ADD, OrderType::BUY_MARKET, 999, 5);

	OMS.update_activeQueue(order1, tradingAccount, matchEngine, orderBook);

	UserOrder order2(Action::ADD, OrderType::BUY_LIMIT, 500, 5);

	OMS.update_activeQueue(order2, tradingAccount, matchEngine, orderBook);


	orderBook.addManuallyToAsks(500, 10);



	
	
	std::cout << "after 1st buy" << std::endl;
	
	
	std::cout << "\n\n\n";
	std::cout << "Layout asks: " << std::endl;
	orderBook.layoutAsks();
	std::cout << "\n\n\n";
	std::cout << "Layout bids: " << std::endl;
	orderBook.layoutBids();
	std::cout << "\n\n\n";






	
	UserOrder order3(Action::ADD, OrderType::BUY_MARKET, 999, 5);
	OMS.update_activeQueue(order3, tradingAccount, matchEngine, orderBook);

	std::cout << "after 2nd buy" << std::endl;


	std::cout << "\n\n\n";
	std::cout << "Layout asks: " << std::endl;
	orderBook.layoutAsks();
	std::cout << "\n\n\n";
	std::cout << "Layout bids: " << std::endl;
	orderBook.layoutBids();
	std::cout << "\n\n\n";
	


	std::cin.get();
}