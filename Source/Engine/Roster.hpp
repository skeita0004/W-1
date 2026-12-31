#pragma once
#include <cstdint>
#include <string>
#include <format>

struct Roster
{
	int32_t  slotID;
	uint32_t ipAddress;

	std::string GetStringFormatIPAddress()
	{
		union
		{
			uint8_t  addrOctet[4];
			uint32_t addr;
		} address;

		address.addr = ipAddress;

		return std::format("{}.{}.{}.{}",
									address.addrOctet[0],
									address.addrOctet[1],
									address.addrOctet[2],
									address.addrOctet[3]);
	}
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Roster, slotID, ipAddress)