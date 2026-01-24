#include <iostream>
#include "orderbook.h"
#include "datatypes.h"
#include <mutex>
#include <shared_mutex>



void logOrderBook::update_logOrderBook(Side side, Action action, double price, int quantity, int unique_id, std::chrono::system_clock::time_point timestamp)
{
	std::unique_lock<std::mutex> lock(mut);
	Order order;
	order.side = side;
	order.action = action;
	order.price = price;
	order.quantity = quantity;
	order.unique_id = unique_id;
	order.timestamp = timestamp;
	ordersAccount.push_back(order);
}
void logOrderBook::layoutLogOB()
{
	std::shared_lock<std::shared_mutex> lock(sharedMut);
	for (auto& order : ordersAccount)
	{
		std::cout << "Side: " << magic_enum::enum_name(order.side) << " Action: " << magic_enum::enum_name(order.action) << " Price: " << order.price << " Quantity: " << order.quantity << " Unique ID: " << order.unique_id << " Timestamp: " << time_point_to_string(order.timestamp) << std::endl;
	}
}