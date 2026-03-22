#include"generateTool.h"

#define func_sin(freq, t, phase, amplitude)  amplitude * sin(2 * PI * freq * t + phase)


int generate_cover_signal(double* cover, const int size) {
	int cnt = 0;
	if (size < SAMPLE_COUNT) return -1;

	for (int i = 0;i < size;i++) {
		double t = i / SAMPLE_RATE;
		cover[i] = func_sin(COVER_FREQ, t, 0, 1);
		if (abs(cover[i]) <= 1.1) cnt++;
	}
	return cnt;
}

int simulate_digital_modulation_signal(unsigned char* message, const int size) {
	if (size > SAMPLE_COUNT) return -1;

	int cnt = 0, k = 1;
	const double Hz = 1 / BPS;

	for (int i = 0;i < size;i++) {
		double t = i / SAMPLE_RATE;
		if (t > Hz * k)
			k++;
		message[i] = func_sin(0.25, t, 0, 1);
		if (abs(message[i]) <= 1.1) cnt++;
	}
	return cnt;
}

int simulate_analog_modulation_signal(double* message, const int size) {
	int cnt = 0;
	if (size > SAMPLE_COUNT) return -1;

	for (int i = 0;i < size;i++) {
		double t = i / SAMPLE_RATE;
		message[i] = func_sin(ANALOG_FREQ, t, 0, 1);
		if (abs(message[i]) <= 1.1) cnt++;
	}
	return cnt;
}

int modulate_digital_frequency(double* cover, const int cover_len, const unsigned char* message, const int msg_len) {
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		if (message[i] != 0) {
			cover[i] = func_sin(COVER_FREQ * 2, i / SAMPLE_RATE, 0, 1);
		}
	}

	return msg_len;
}

int modulate_analog_frequency(double* cover, const int cover_len, const  double* message, const int msg_len) {
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		cover[i] = func_sin(COVER_FREQ * (1 + message[i]), i / SAMPLE_RATE, 0, 1);
	}

	return msg_len;
}

int modulate_digital_amplitude(double* cover, const int cover_len, const unsigned char* message, const int msg_len) {
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		cover[i] = func_sin(COVER_FREQ, i / SAMPLE_RATE, 0, (unsigned int)message[i]);
	}

	return msg_len;
}

int modulate_analog_amplitude(double* cover, const int cover_len, const double* message, const int msg_len) {
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		cover[i] = func_sin(COVER_FREQ, i / SAMPLE_RATE, 0, message[i]);
	}

	return msg_len;
}

int modulate_digital_phase(double* cover, const int cover_len, const unsigned char* message, const int msg_len){
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		cover[i] = func_sin(COVER_FREQ, i / SAMPLE_RATE, PI * (unsigned int)message[i], 1);
	}

	return msg_len;
}
int modulate_analog_phase(double* cover, const int cover_len, const double* message, const int msg_len) {
	int flag = generate_cover_signal(cover, cover_len);
	if (flag == -1) {
		std::cout << "The carrier length is too short to accommodate all the information." << std::endl;
		return -1;
	}

	for (int i = 0;i < msg_len;i++) {
		cover[i] = func_sin(COVER_FREQ, i / SAMPLE_RATE, PI * message[i], 1);
	}

	return msg_len;
}