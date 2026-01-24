#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include "orderbook.h"
#include "datatypes.h"
#include "marketsimulation.h"

using namespace std::chrono_literals;




// Temporary Simulation Solution


void market_data_feed(OrderBook& order, int feed_id, logOrderBook& logOB)
{
	thread_local std::mt19937 rng(std::random_device{}());

	std::uniform_int_distribution<int> side_dist(0, 1);
	std::uniform_int_distribution<int> action_dist(0, 2);
	std::uniform_real_distribution<double> price_dist(80.0, 90.0);
	std::uniform_int_distribution<int> quantity_dist(1, 50);

    for (int i = 0; i < 10; i++)
    {
        Side side = static_cast<Side>(side_dist(rng));
        Action action = static_cast<Action>(action_dist(rng));
        double ranPrice = price_dist(rng);
        int ranQuantity = quantity_dist(rng);
        int unique_id = feed_id * 1000 + i;  

        order.update_orderbook(side, action, ranPrice, ranQuantity, unique_id, logOB);
        std::this_thread::sleep_for(10ms);
    }
}