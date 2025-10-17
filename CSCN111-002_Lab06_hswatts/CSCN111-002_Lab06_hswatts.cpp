// CSCN111-002 Lab 06 
// Authored by: Hannah Swatts 
// Authored on: 10/17/2025


// Preprocessor Includes 
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string> 
using namespace std;


int main() {
	// set decimal prescision 
	cout << fixed << setprecision(2);

	string product_name;
	double product_price = 0.0;
	double shipping_cost = 0.0;
	double discount_percent = 0.0;
	int multiplier = 1;
	const double tax_rate = 0.07;
	bool shipping_selected = false;
	bool all_selected = false;
	char choice;

	ifstream input_file("product_info.txt");
	if (!input_file) {
		cerr << "Error opening the file." << endl;
		return 1;
	}

	input_file >> quoted(product_name) >> product_price >> shipping_cost;

	// display header 
	cout << "----------------------------------" << endl;
	cout << "          The Novel Blend\n";
	cout << "           Coffee Company\n";
	cout << "----------------------------------" << endl;

	const int labelWidth = 20;

	cout << left << setw(labelWidth) << "Selected Product:"
		<< product_name << endl;

	cout << left << setw(labelWidth) << "Price: "
		<< fixed << setprecision(2) << "$"<< product_price << endl;

	cout << left << setw(labelWidth) << "Shipping Cost: "
		<< fixed << setprecision(2) << "$" << shipping_cost << endl;
	
	/* display product info
	cout << "\n\nSelected Product: " << product_name;
	cout << "\nPrice: $" << product_price;
	cout << "\nShipping Cost: $" << shipping_cost;*/

	
	do {
		// display menu 
		cout << "\n----------------------------------" << endl;
		cout << "     Product Customization Menu";
		cout << "\n----------------------------------" << endl;
		cout << "S - Add shipping cost\n";
		cout << "D - Apply discount percentage\n";
		cout << "M - Change quantity (multiplier)\n";
		cout << "Q - Quit and show final invoice\n";
		cout << "\nEnter your choice: ";

		// get quantity 
		cin >> choice;
		choice = toupper(choice); // makes sure selection is in upper case 

		switch (choice) {
		case 'S':
			if (!shipping_selected) {
				shipping_selected = true;
				cout << "\nShipping Cost of $" << shipping_cost << " added to your order.\n";
			}
			else {
				cout << "\nShipping has already been added to your order.\n";
			}
			break;

		case 'D':
			if (discount_percent == 0.0) {
				cout << "\nEnter discount percentage (0-100): ";
				cin >> discount_percent;
				while (discount_percent < 0 || discount_percent > 100) {
					cout << "\nInvalid input. Enter discount percentage (0-100): ";
					cin >> discount_percent;
				}
				cout << discount_percent << "% Discount applied to your order.\n";
			}
			else {
				cout << "\nDiscount has alredy been applied to your order.\n";
			}
			break;

		case 'M':
			if (multiplier == 1) {
				cout << "\nEnter quantity multiplier: ";
				cin >> multiplier;
				while (multiplier < 1) {
					cout << "\nInvalid input. Multiplier must be at least 1.\n";
					cin >> multiplier;
				}
				cout << "\nQuantity in order: " << multiplier << endl;
			}
			else {
				cout << "\nMultiplier has already been set to your order.\n";
			}
			break;

		case 'Q':
			cout << "\nGenerating Invoice...\n";
			break;

		default:
			cout << "\n\nInvalid option. Please enter S, D, M, or Q to continue\n\n";
			break;
		}

		if (shipping_selected && discount_percent > 0.0 && multiplier > 1) {
			all_selected = true;
		}
	} while (choice != 'Q' && !all_selected);

	// more variables and calculations
	double subtotal = product_price * multiplier;
	double discount_amount = subtotal * (discount_percent / 100.0);
	double shipping_amount = shipping_selected ? shipping_cost : 0.0;
	double tax = (subtotal - discount_amount + shipping_amount) * tax_rate;
	double total = subtotal - discount_amount + shipping_amount + tax;


	// print final innvoice 
	cout << "\n==================================";
	cout << "\n        Product Invoice";
	cout << "\n==================================";
	cout << "\nProduct: " << product_name << endl;
	cout << "Original Price: " << product_price << endl;
	cout << "Quantity: " << multiplier << endl;
	cout << "Subtotal: $" << subtotal << endl;
	cout << "----------------------------------" << endl;
	cout << "Discount: -$" << discount_amount << endl;
	cout << "Shipping: $" << shipping_amount << endl;
	cout << "Tax (7%): $ " << tax << endl;
	cout << "----------------------------------" << endl;
	cout << "Total: $" << total << endl;
	cout << "\nThank you for shopping at The Novel Blend Coffee Company\n\n\n";
	
	input_file.close();
	return 0;
}