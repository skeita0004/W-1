#pragma once

#include <json.hpp>

using Json = nlohmann::json;

class IPeer
{
public:
	virtual void Initialize() = 0;
	virtual void Update()     = 0;
	virtual void Release() = 0;

	virtual void Send(const Json& _data) = 0;
	virtual Json Recv() = 0;
};