#include <iostream>
#include <exception>
#include "Handbook.h"

using namespace std;

int main()
{
	try
	{
		cout << "\n====== HANDBOOK ======\n";
		Handbook handbook;
		handbook.LoadFromFile();
		int choice;

		do
		{
			cout << "\n1.Add company" << endl;
			cout << "2.Search by name" << endl;
			cout << "3.Search by owner" << endl;
			cout << "4.Search by phone" << endl;
			cout << "5.Search by address" << endl;
			cout << "6.Search by activity" << endl;
			cout << "7.Display all" << endl;
			cout << "8.Delete company" << endl;
			cout << "Your choice: ";
			cin >> choice;
			switch (choice)
			{
			case 1:
				handbook.AddCompany();
				break;
			case 2:
				handbook.SearchByName();
				break;
			case 3:
				handbook.SearchByOwner();
				break;
			case 4:
				handbook.SearchByPhone();
				break;
			case 5:
				handbook.SearchByAddress();
				break;
			case 6:
				handbook.SearchByActivity();
				break;
			case 7:
				handbook.DisplayAll();
				break;
			case 8:
				handbook.DeleteCompany();
				break;
			case 0:
				cout << "Goodbye!" << endl;
				break;
			default:
				cout << "Invalid input." << endl;
			}
		} while (choice != 0);
	}
	catch (const std::exception& error)
	{
		cerr << "Error: " << error.what() << endl;
		return 1;
	}

	return 0;
}
