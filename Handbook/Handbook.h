#pragma once
#include <iostream>
#include <vector>
#include "Company.h"

class Handbook
{
private:
	std::vector<Company> Companies;
	std::string ReadString(std::ifstream& file);
	void WriteString(std::ofstream& file, const std::string& value);
	void SaveToFile();
	bool IsEmpty() const;


public:
	Handbook() = default;

	void AddCompany();
	void SearchByName();
	void SearchByOwner();
	void SearchByPhone();
	void SearchByActivity();
	void SearchByAddress();
	void DeleteCompany();
	void DisplayAll();
	void LoadFromFile();
};