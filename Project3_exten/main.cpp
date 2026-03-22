#include<iostream>
#include<iomanip>
#include"generateTool.h"
using namespace std;

int main()
{
	int test_size = 50000;
	double* cover = new double[test_size];
	unsigned char* digital_msg = new unsigned char[10];
	double* analog_msg = new double[10];

	for (int i = 0; i < 10; i++) {
		digital_msg[i] = i % 2;
		analog_msg[i] = (double)i / 10.0;
	}

	cout << "Testing modulation functions..." << endl;
	cout << fixed << setprecision(4);

	if (modulate_digital_frequency(cover, test_size, digital_msg, 10) >= 0) {
		cout << "Digital FM: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Digital FM failed" << endl;
	}

	if (modulate_analog_frequency(cover, test_size, analog_msg, 10) >= 0) {
		cout << "Analog FSK: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Analog FSK failed" << endl;
	}

	if (modulate_digital_amplitude(cover, test_size, digital_msg, 10) >= 0) {
		cout << "Digital ASK: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Digital ASK failed" << endl;
	}

	if (modulate_analog_amplitude(cover, test_size, analog_msg, 10) >= 0) {
		cout << "Analog AM: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Analog AM failed" << endl;
	}

	if (modulate_digital_phase(cover, test_size, digital_msg, 10) >= 0) {
		cout << "Digital PSK: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Digital PSK failed" << endl;
	}

	if (modulate_analog_phase(cover, test_size, analog_msg, 10) >= 0) {
		cout << "Analog PM: ";
		for (int i = 0; i < 10; i++) cout << cover[i] << " ";
		cout << endl;
	} else {
		cout << "Analog PM failed" << endl;
	}

	delete[] cover;
	delete[] digital_msg;
	delete[] analog_msg;

	return 0;
}
