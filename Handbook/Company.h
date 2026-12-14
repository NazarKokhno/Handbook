#pragma once
#include <string>


class Company
{
private:
	std::string CompanyName;
	std::string Owner;
	std::string Phone;
	std::string Address;
	std::string Activity;
public:
	Company();

	Company(const std::string& companyName,
		const std::string& owner,
		const std::string& phone,
		const std::string& address,
		const std::string& activity);

	std::string GetCompanyName() const;
	std::string GetOwner() const;
	std::string GetPhone() const;
	std::string GetAddress() const;
	std::string GetActivity() const;

	void SetCompanyName(const std::string& companyName);
	void SetOwner(const std::string& owner);
	void SetPhone(const std::string& phone);
	void SetAddress(const std::string& address);
	void SetActivity(const std::string& activity);
};