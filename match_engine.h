#pragma once

#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include "datatypes.h"
#include <shared_mutex>
#include <condition_variable>

class OrderManagementSystem;
class OrderBook;
struct SharedData;


class MatchEngine
{
private:
    std::shared_mutex sharedMut;
    OrderManagementSystem& m_OMS;
    OrderBook& m_orderBook;
    std::thread m_limitConsumerThread;
    SharedData& m_SharedData;
public:
    MatchEngine(OrderManagementSystem& OMS, OrderBook& orderBook, SharedData& sharedData);
    ~MatchEngine();
    void match_order(UserOrder& order, OrderBook& orderBook);
    double get_best_bid(OrderBook& orderBook);
    double get_best_ask(OrderBook& orderBook);
    double pendingLimits();
};
