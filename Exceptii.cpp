#include "Exceptii.h"

Exceptii::Exceptii(int id, string msg) :id(id), msg(msg)
{
}

string Exceptii::getMsg()
{
	return msg;
}
