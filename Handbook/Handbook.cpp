#include "Handbook.h"
#include <limits>
#include <stdexcept>
#include <fstream>
#include <cstdint>
#include <string>


bool Handbook::IsEmpty() const
{
	if (Companies.empty())
	{
		std::cout << "Handbook is empty." << std::endl;
		return true;
	}

	return false;
}

std::string Handbook::ReadString(std::ifstream& file)
{
	uint32_t size;
	file.read(reinterpret_cast<char*>(&size), sizeof(size));

	if (!file)
		throw std::runtime_error("Failed to read string size.");

	if (size > 1024 * 1024)
		throw std::runtime_error("Invalid string size.");

	std::string value(size, '\0');
	file.read(value.data(), size);

	if (!file)
		throw std::runtime_error("Failed to read string data.");

	return value;
}
void Handbook::LoadFromFile()
{
	std::ifstream file("handbook.dat", std::ios::binary);

	if (!file.is_open())
		return;

	uint32_t count;

	file.read(reinterpret_cast<char*>(&count), sizeof(count));

	if (!file)
		throw std::runtime_error("Failed to read company count.");

	if (count > 100000)
		throw std::runtime_error("Invalid company count.");

	Companies.clear();

	for (uint32_t i = 0; i < count; ++i)
	{
		std::string companyName = ReadString(file);
		std::string owner = ReadString(file);
		std::string phone = ReadString(file);
		std::string address = ReadString(file);
		std::string activity = ReadString(file);

		Companies.emplace_back(
			companyName,
			owner,
			phone,
			address,
			activity
		);
	}

	file.close();
}

void Handbook::WriteString(std::ofstream& file, const std::string& value)
{
	uint32_t size = static_cast<uint32_t>(value.size());

	file.write(reinterpret_cast<const char*>(&size), sizeof(size));

	file.write(value.data(), size);
}
void Handbook::SaveToFile()
{
	std::ofstream file("handbook.dat", std::ios::binary);

	if (!file.is_open())
		throw std::runtime_error("Failed to open file.");

	uint32_t count = static_cast<uint32_t>(Companies.size());

	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const auto& company : Companies)
	{
		WriteString(file, company.GetCompanyName());
		WriteString(file, company.GetOwner());
		WriteString(file, company.GetPhone());
		WriteString(file, company.GetAddress());
		WriteString(file, company.GetActivity());
	}

	if (!file)
		throw std::runtime_error("Failed to save handbook.");

	file.close();
}

void Handbook::AddCompany()
{
	Company company;
	std::string name;
	std::string owner;
	std::string phone;
	std::string address;
	std::string activity;

	std::cout << "\nEnter company name: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, name);
	for (const auto& existingCompany : Companies)
	{
		if (existingCompany.GetCompanyName() == name)
			throw std::runtime_error("This company has already been added");
	}
	
	company.SetCompanyName(name);

	std::cout << "Enter owner: ";
	std::getline(std::cin, owner);
	company.SetOwner(owner);

	std::cout << "Enter phone number: ";
	std::getline(std::cin, phone);
	company.SetPhone(phone);


	std::cout << "Enter address: ";
	std::getline(std::cin, address);
	company.SetAddress(address);

	std::cout << "Enter business activity: ";
	std::getline(std::cin, activity);
	company.SetActivity(activity);

	Companies.push_back(company);

	SaveToFile();

	std::cout << "Company successfully added!" << std::endl;
}
void Handbook::SearchByName()
{
	if (IsEmpty())
		return;
	
	std::string name;
	bool isFound = false;

	std::cout << "\nEnter company name: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, name);
	

	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetCompanyName() == name)
		{
			std::cout << "\n-------------------------\n";
			std::cout << "[" << it->GetCompanyName() << "]" << '\n';
			std::cout << it->GetOwner() << '\n';
			std::cout << it->GetPhone() << '\n';
			std::cout << it->GetAddress() << '\n';
			std::cout << it->GetActivity() << '\n';
			isFound = true;
			std::cout << "\n-------------------------\n";
			break;
		}
		
	}
	if (!isFound)
	{
		std::cout << "Company not found." << std::endl;
	}
}
void Handbook::SearchByOwner()
{
	if (IsEmpty())
		return;

	std::string owner;
	bool isFound = false;

	std::cout << "\nEnter owner: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, owner);


	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetOwner() == owner)
		{
			std::cout << "\n-------------------------\n";
			std::cout << it->GetCompanyName() << '\n';
			std::cout << "[" << it->GetOwner() << "]" << '\n';
			std::cout << it->GetPhone() << '\n';
			std::cout << it->GetAddress() << '\n';
			std::cout << it->GetActivity() << '\n';
			std::cout << "\n-------------------------\n";
			isFound = true;
			break;
		}

	}
	
	if (!isFound)
	{
		std::cout << "Owner not found." << std::endl;
	}
}

void Handbook::SearchByPhone()
{
	if (IsEmpty())
		return;

	std::string phone;
	bool isFound = false;

	std::cout << "\nEnter phone: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, phone);


	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetPhone() == phone)
		{
			std::cout << "\n-------------------------\n";
			std::cout << it->GetCompanyName() << '\n';
			std::cout << it->GetOwner() << '\n';
			std::cout << "[" << it->GetPhone() << "]" << '\n';
			std::cout << it->GetAddress() << '\n';
			std::cout << it->GetActivity() << '\n';
			std::cout << "\n-------------------------\n";
			isFound = true;
			break;
		}

	}

	if (!isFound)
	{
		std::cout << "Phone not found." << std::endl;
	}
}
void Handbook::SearchByActivity()
{

	if (IsEmpty())
		return;

	std::string activity;
	bool isFound = false;

	std::cout << "\nEnter activity: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, activity);


	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetActivity() == activity)
		{
			std::cout << "\n-------------------------\n";
			std::cout << it->GetCompanyName() << '\n';
			std::cout << it->GetOwner() << '\n';
			std::cout << it->GetPhone() << '\n';
			std::cout << it->GetAddress() << '\n';
			std::cout << "[" << it->GetActivity() << "]" << '\n';
			std::cout << "\n-------------------------\n";
			isFound = true;
			break;
		}

	}

	if (!isFound)
	{
		std::cout << "Activity not found." << std::endl;
	}
}
void Handbook::SearchByAddress()
{

	if (IsEmpty())
		return;

	std::string address;
	bool isFound = false;

	std::cout << "\nEnter address: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, address);


	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetAddress() == address)
		{
			std::cout << "\n-------------------------\n";
			std::cout << it->GetCompanyName() << '\n';
			std::cout << it->GetOwner() << '\n';
			std::cout << it->GetPhone() << '\n';
			std::cout << "[" << it->GetAddress() << "]" << '\n';
			std::cout << it->GetActivity() << '\n';
			std::cout << "\n-------------------------\n";
			isFound = true;
			break;
		}

	}

	if (!isFound)
	{
		std::cout << "Address not found." << std::endl;
	}
}

void Handbook::DeleteCompany()
{
	if (IsEmpty())
		return;

	std::string name;
	std::cout << "\nEnter company name to delete: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, name);

	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		if (it->GetCompanyName() == name)
		{
			std::cout << "\n-------------------------\n";
			std::cout << "[" << it->GetCompanyName() << "]" << '\n';
			std::cout << it->GetOwner() << '\n';
			std::cout << it->GetPhone() << '\n';
			std::cout << it->GetAddress() << '\n';
			std::cout << it->GetActivity() << '\n';
			std::cout << "\n-------------------------\n";

			Companies.erase(it);
			SaveToFile();
			std::cout << "Company successfully deleted." << std::endl;
			return;
		}
	}

	std::cout << "Company not found." << std::endl;
}

void Handbook::DisplayAll()
{
	if (IsEmpty())
		return;


	std::cout << "\n-------------------------\n";

	for (auto it = Companies.begin(); it != Companies.end(); ++it)
	{
		std::cout << it->GetCompanyName() << '\n';
		std::cout << it->GetOwner() << '\n';
		std::cout << it->GetPhone() << '\n';
		std::cout << it->GetAddress() << '\n';
		std::cout << it->GetActivity() << '\n';
		std::cout << "\n-------------------------\n";
	}
}