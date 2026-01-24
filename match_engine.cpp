
#include "match_engine.h"
#include "orderbook.h"  
#include "order_management_system.h"
#include <shared_mutex>
#include <iostream>

//Constructor

MatchEngine::MatchEngine(OrderManagementSystem& OMS, OrderBook& orderBook, SharedData& sharedData) : m_OMS(OMS), m_orderBook(orderBook), m_SharedData(sharedData) {
    m_limitConsumerThread = std::thread(&MatchEngine::pendingLimits, this);
}

//Destructor

MatchEngine::~MatchEngine() {
    std::unique_lock<std::mutex> lock(m_SharedData.mtx);
    m_SharedData.stopFlag = true;
    m_SharedData.cv.notify_all();
    lock.unlock(); // release before join
    if (m_limitConsumerThread.joinable())
        m_limitConsumerThread.join();
    else
        std::cout << "non joinable Consumer Match ENgine thread\n";
}


void MatchEngine::match_order(UserOrder& userOrder, OrderBook& orderBook)
{
    switch (userOrder.get_orderType())
    {
    case OrderType::BUY_MARKET:
        orderBook.update_asks(userOrder);
        break;
    case OrderType::SELL_MARKET:
        orderBook.update_bids(userOrder);
        break;
    }

    
}
double MatchEngine::get_best_bid(OrderBook& orderBook)
{
    std::shared_lock<std::shared_mutex> lock(sharedMut);
    if (orderBook.get_bids().empty())
    {
        throw std::runtime_error("Bids map is empty. Cannot get the highest bid.");
    }
    double highestSellPrice = orderBook.get_bids().rbegin()->first;
    return highestSellPrice;
}
double MatchEngine::get_best_ask(OrderBook& orderBook)
{
    std::shared_lock<std::shared_mutex> lock(sharedMut);
    if (orderBook.get_asks().empty())
    {
        throw std::runtime_error("Bids map is empty. Cannot get the lowest ask.");
    }
    double lowestBuyPrice = orderBook.get_asks().begin()->first;
    return lowestBuyPrice;
}
double MatchEngine::pendingLimits() {
    while (true) {
        std::unique_lock<std::mutex> lock(m_SharedData.mtx);

		FillResult fillResult;
        
        m_SharedData.cv.wait(lock, [this] {return m_SharedData.readyFlag || m_SharedData.stopFlag; });

        // Check for shutdown
        if (m_SharedData.stopFlag) break;

        m_SharedData.readyFlag = false;

        auto pendingOrders = m_OMS.get_pendingLists();

        lock.unlock(); // ? release SharedData mutex before calling into OrderBook

        std::cout << "waiting worker is unlocked!\n";

        for (auto& userOrder : pendingOrders) {
            fillResult = m_orderBook.add_limitOrders(userOrder); // this uses bookMutex safely
			m_OMS.update_pendingLists(fillResult);
        }
    }
    
    return 0;
}