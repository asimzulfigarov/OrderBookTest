#pragma once


class TradingAccount {
private:
	int balance;
public:
	TradingAccount(int balance_) : balance(balance_) {}

	int get_balance() {
		return balance;
	}
};