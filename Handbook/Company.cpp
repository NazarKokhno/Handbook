#include "Company.h"

Company::Company()
    : CompanyName(""),
    Owner(""),
    Phone(""),
    Address(""),
    Activity("")
{}

Company::Company(const std::string& companyName,
    const std::string& owner,
    const std::string& phone,
    const std::string& address,
    const std::string& activity)
    : CompanyName(companyName),
    Owner(owner),
    Phone(phone),
    Address(address),
    Activity(activity) {}

std::string Company::GetCompanyName() const
{
    return CompanyName;
}
std::string Company::GetOwner() const
{
    return Owner;
}
std::string Company::GetPhone() const
{
    return Phone;
}
std::string Company::GetAddress() const
{
    return Address;
}
std::string Company::GetActivity() const
{
    return Activity;
}

void Company::SetCompanyName(const std::string& companyName)
{
    CompanyName = companyName;
}
void Company::SetOwner(const std::string& owner)
{
    Owner = owner;
}
void Company::SetPhone(const std::string& phone)
{
    Phone = phone;
}
void Company::SetAddress(const std::string& address)
{
    Address = address;
}
void Company::SetActivity(const std::string& activity)
{
    Activity = activity;
}


