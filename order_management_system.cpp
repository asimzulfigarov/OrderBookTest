
#include "order_management_system.h"




void OrderManagementSystem::update_activeQueue(UserOrder& userOrder, TradingAccount& tradingAccount, MatchEngine& matchEngine, OrderBook& orderBook)
{
	if (userOrder.get_quantity() <= 0) {
		std::cout << "You have entered incorrect quantity!" << std::endl; // temporary check solution
	}
	if (userOrder.get_purchaseValue() > tradingAccount.get_balance()) {
		std::cout << "You do not have enough funds \nYour purchase value is : " << userOrder.get_purchaseValue() << std::endl
			<< "Your Trading Balance is " << tradingAccount.get_balance();
	}

	activeOrdersQueue.push_back(userOrder);

	if (userOrder.get_orderType() == OrderType::BUY_LIMIT || userOrder.get_orderType() == OrderType::SELL_LIMIT)
		pendingLists.push_back(userOrder);      // Temporary solution - make helper function that updates all the lsitst based on userOder::Status



	switch (userOrder.get_action())
	{
		case Action::ADD:
			matchEngine.match_order(userOrder, orderBook);
			break;
		case Action::MODIFY:
			break;
		case Action::DELETE:
			break; 
	}
	
}

std::vector<UserOrder> OrderManagementSystem::get_pendingLists() {
	return pendingLists;
}

void OrderManagementSystem::update_pendingLists(FillResult& fillResult) {
	switch (fillResult.status)
	{
	case OrderStatus::FILLED:
		auto it = std::find_if(pendingLists.begin(), pendingLists.end(),
			[&](const UserOrder& o) { return o.get_unqID() == fillResult.unique_id; });

		if (it != pendingLists.end()) {
			// Deduct the filled quantity
			it->set_quantity(it->get_quantity() - fillResult.filledQty);

			// Update status
			it->set_status(fillResult.status);

			// Optionally remove fully filled orders
			if (it->get_quantity() <= 0) {
				pendingLists.erase(it);
			}
		}
		else {
			std::cout << "Warning: fillResult refers to unknown order ID " << fillResult.unique_id << std::endl;
		}
		break;
	}
}

void OrderManagementSystem::layout_queue()
{

}

void OrderManagementSystem::layout_doneDeals()
{
	

	//price in buys and sells shows the first price, but it should be fixed, most likely to show average price
}