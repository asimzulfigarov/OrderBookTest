#include <iostream>
#include "orderbook.h"
#include <mutex>
#include <shared_mutex>
#include "logs.h"



//Constructor

OrderBook::OrderBook(SharedData& sharedData) : m_SharedData(sharedData) {}

void OrderBook::update_orderbook(Side side, Action action, double price, int quantity, int unique_id, logOrderBook& logOB)
{
	std::unique_lock<std::shared_mutex> lock(sharedMut);
	switch (side)
	{
		case Side::BUY:
			switch (action)
			{
				case Action::ADD:
					bids[price] += quantity;
					break;
				case Action::MODIFY:
					bids[price] = quantity;
					break;
				case Action::DELETE:
					bids.erase(price);
					break;
				default:
					std::cout << "provided ACTION is not recognized!" << std::endl;
					break;
			}
			break;
		case Side::SELL:
			switch (action)
			{
			case Action::ADD:
				asks[price] += quantity;
				break;
			case Action::MODIFY:
				asks[price] = quantity;
				break;
			case Action::DELETE:
				asks.erase(price);
				break;
			default:
				std::cout << "provided ACTION is not recognized!" << std::endl;
				break;
			}
			break;
		default:
			std::cout << "provided SIDE is not recognized!" << std::endl;
			break;
	}
	auto timestamp = std::chrono::system_clock::now();
	logOB.update_logOrderBook(side, action, price, quantity, unique_id, timestamp);
}

//NEW

std::map<double, int>& OrderBook::get_bids() {
	return bids;
}

std::map<double, int>& OrderBook::get_asks() {
	return asks;
}

//////////// Update BIDS and asksk are redundant. they should check switches of ordertype, they are already checked on match engine level - fix it /////////////


FillResult OrderBook::update_bids(UserOrder& userOrder) {
	std::unique_lock<std::shared_mutex> lock(sharedMut);
	if (bids.empty()) {
		std::cout << "OrderBook::update_bids :    asks list is empty!" << std::endl;
		return { OrderStatus::CANCELED, 0, 0 };
	}

	//Set price logic
	double price = userOrder.get_price();
	if (userOrder.get_orderType() == OrderType::BUY_MARKET)
		price = get_best_ask();

	if (userOrder.get_orderType() == OrderType::SELL_MARKET)
		price = get_best_bid();
	

	auto it = bids.find(price);
	if (it != bids.end() && it->second >= userOrder.get_quantity()) {
		it->second -= userOrder.get_quantity();


		// notify pending trades
		std::unique_lock<std::mutex> signalLock(m_SharedData.mtx);
		m_SharedData.readyFlag = true;
		signalLock.unlock();
		m_SharedData.cv.notify_one();


		return { OrderStatus::FILLED, price, userOrder.get_quantity() };
	}


	return { OrderStatus::REJECTED, 0, 0 };
}
FillResult OrderBook::update_asks(UserOrder& userOrder) {
	std::unique_lock<std::shared_mutex> lock(sharedMut);
	if (asks.empty()) { 
		std::cout << "OrderBook::update_asks :    asks list is empty!" << std::endl; 
		return {OrderStatus::CANCELED, 0, 0};
	}

	//Set price logic - if its limit then if statements are passed and user defined price is set
	double price = userOrder.get_price();
	if (userOrder.get_orderType() == OrderType::BUY_MARKET)
		price = get_best_ask();

	if (userOrder.get_orderType() == OrderType::SELL_MARKET)
		price = get_best_bid();



	auto it = asks.find(price);
	if (it != asks.end() && it->second >= userOrder.get_quantity()) {
		it->second -= userOrder.get_quantity();

		//hereeeeee

		// notify pending trades
		std::unique_lock<std::mutex> signalLock(m_SharedData.mtx);
		m_SharedData.readyFlag = true;
		signalLock.unlock();
		m_SharedData.cv.notify_one();

		return { OrderStatus::FILLED, price, userOrder.get_quantity() };
	}

	return { OrderStatus::REJECTED, 0, 0 };
}

FillResult OrderBook::add_limitOrders(UserOrder& userOrder) {
	FillResult fillResult = { OrderStatus::DEFAULT, 0, 0 };
	if (userOrder.get_orderType() == OrderType::BUY_LIMIT) {
		fillResult = update_asks(userOrder);
		fillResult.status = OrderStatus::FILLED;
	}
		
	else if (userOrder.get_orderType() == OrderType::SELL_LIMIT) {
		fillResult = update_bids(userOrder);
		fillResult.status = OrderStatus::FILLED;
	}
	
	return fillResult;
}

double OrderBook::get_best_bid()
	{
	double highestSellPrice{ 0 };
		if (!bids.empty())
			highestSellPrice = bids.rbegin()->first;
		
		return highestSellPrice;
	}

double OrderBook::get_best_ask()
	{
		double lowestBuyPrice{ 0 };
		if (!asks.empty())
			lowestBuyPrice = asks.begin()->first;

		return lowestBuyPrice;
	}


///





void OrderBook::layoutBids()
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	int i{ 0 };
	for (const auto& pair : bids)
	{
		std::cout << i << ":  " << "Price: " << pair.first << "\t" << "Quantity: " << pair.second << std::endl;
		i++;
	}
}
void OrderBook::layoutAsks()
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	int i{ 0 };
	for (const auto& pair : asks)
	{
		std::cout << i << ":  " << "Price: " << pair.first << "\t" << "Quantity: " << pair.second << std::endl;
		i++;
	}
}





void OrderBook::addManuallyToAsks(double price, int quantity)
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	asks[price] = quantity;
}
void OrderBook::addManuallyToBids(double price, int quantity)
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	bids[price] = quantity;
}
bool OrderBook::empty() const
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	return asks.empty() && bids.empty();
}


