#pragma once
#include <chrono>
#include <iomanip>
#include <sstream>
#include "magic_enum.hpp"
#include <mutex>
#include <condition_variable>


enum class Side { BUY , SELL };
enum class Action { ADD, MODIFY, DELETE };
enum class OrderType { BUY_MARKET, BUY_LIMIT, SELL_MARKET, SELL_LIMIT };
enum class OrderStatus { PENDING, PARTIALLY_FILLED, FILLED, CANCELED, DEFAULT, REJECTED };

struct Order
{
    Side side;
	Action action;
	double price;
	int quantity;
    int unique_id;
	std::chrono::system_clock::time_point timestamp;
};


class  UserOrder
{
public:
    UserOrder(Action action_, OrderType orderType_, double price_, int quantity_)
        : action(action_), orderType(orderType_), price(price_), quantity(quantity_), unique_id(++nextId), timestamp(std::chrono::system_clock::now())
    {

    }
    
public:
    //getters
    int get_purchaseValue() const {
        return price * quantity;
    }
    int get_quantity() const {
        return quantity;
    }
    double get_price() const {
        return price;
    }
    Action get_action() const {
        return action;
    }
    OrderType get_orderType() const {
        return orderType;
    }
    int get_unqID() const {
        return unique_id;
    }
    OrderStatus get_status() const{
        return orderStatus;
    }
    //setters
    void set_quantity(int newQty) {
        quantity = newQty;
    }
    void set_status(OrderStatus& newStatus) {
        orderStatus = newStatus;
    }
private:
    Action action;
    OrderType orderType;
    double price;
    int quantity;
    std::chrono::system_clock::time_point timestamp;
    inline static int nextId = 0;
    int unique_id;
    OrderStatus orderStatus;
};

struct SharedData {
    std::mutex mtx;

    std::condition_variable cv;
    bool readyFlag{ false };
    bool stopFlag{ false };
};

inline std::string time_point_to_string(const std::chrono::system_clock::time_point& tp)
{
    std::time_t time = std::chrono::system_clock::to_time_t(tp);
    std::tm tm;
    localtime_s(&tm, &time);  

    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}


struct FillResult {
	OrderStatus status;
    double fillPrice;
    int filledQty;
    int unique_id;
};