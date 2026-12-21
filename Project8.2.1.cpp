#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

using namespace std;

atomic<int> clients{ 0 };
atomic<bool> finished{ false };

void clientThread() {
	for (int i = 0; i < 5; ++i) {
		this_thread::sleep_for(chrono::seconds(1));

		clients.fetch_add(1, memory_order_seq_cst);
		cout << "[Клиент] Пришел. В очереди: " << clients.load() << endl;
	}
	finished.store(true, memory_order_relaxed);
}

void operatorThread() {
	while (true) {
		this_thread::sleep_for(chrono::seconds(2));

		int current = clients.load(memory_order_relaxed);

		if (current > 0) {
			clients.fetch_sub(1, memory_order_seq_cst);
			cout << "[Операционист] Обслужил. В очереди: " << clients.load() << endl;
		}
		else if (finished.load(memory_order_seq_cst)) {
			break;
		}
	}
}

int main() {
	setlocale(LC_ALL, "Russian");
	cout << "Начало работы" << endl;
	thread t1(clientThread);
	thread t2(operatorThread);
	t1.join();
	t2.join();
	cout << "Конец работы" << endl;
	return 0;
}