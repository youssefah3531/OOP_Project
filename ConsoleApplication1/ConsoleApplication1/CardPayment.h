#pragma once
#include "Payment.h"
#include <string>
using namespace std;
class CardPayment :public Payment
{
private:
	string cardNumber;
public:
	void setCardNumber(string num);
	string getCardNumber();
	bool validateCard();
	void pay() override;
};

