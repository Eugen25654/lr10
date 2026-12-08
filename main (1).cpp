#include <iostream>
#include <string>
#include "windows.h"
using namespace std;
struct lessons {
	string day;
	string date;
	int number;
	string startTime;
	string group;
	string subject;
	string aud;
	string teacher;
};
void show_day(lessons l) {
	cout << "Day: " << l.day << endl;
	cout << "Date: " << l.date << endl;
	cout << "Number: " << l.number << endl;
	cout << "Start Time: " << l.startTime << endl;
	cout << "Group: " << l.group << endl;
	cout << "Subject: " << l.subject << endl;
	cout << "Auditorium: " << l.aud << endl;
	cout << "Teacher: " << l.teacher << endl;
	cout << "-------------------------" << endl;
}
void scheduleByDay(const lessons schedule[], int n, string targetDay) {
    bool found = false;
    cout << "\nРозклад на день: " << targetDay << endl;
	for (int i = 0; i < n; i++) {
		if (schedule[i].day == targetDay) {
			show_day(schedule[i]);
			found = true;
		}
	}
	if (!found) {
		cout << "На цей день уроків не знайдено" << endl;
	}
};
void eachTeacher(const lessons schedule[], int n, string targetTeacher) {
	bool found = false;
	cout << "\nРозклад для вчителя: " << targetTeacher << endl;
	for (int i = 0; i < n; i++) {
		if (schedule[i].teacher == targetTeacher) {
			show_day(schedule[i]);
			found = true;
		}
	}
	if (!found) {
		cout << "Уроків для цього вчителя не знайдено" << endl;
	}
};
void mostLoadedTeacher(const lessons schedule[], int n) {
    const string days[7] = {
        "Понеділок", "Вівторок", "Середа", "Четвер", "П'ятниця", "Субота", "Неділя"
    };
    cout << "\nМаксимально завантажений вчитель по днях тижня:" << endl;
    for (int d = 0; d < 7; d++) {
        int maxLessons = 0;
        string bestTeacher = "";
        for (int i = 0; i < n; i++) {
            if (schedule[i].day != days[d]) continue;
            int count = 0;
            for (int k = 0; k < n; k++) {
                if (schedule[k].day == days[d] && schedule[k].teacher == schedule[i].teacher) {
                    count++;
                }
            }
            if (count > maxLessons) {
                maxLessons = count;
                bestTeacher = schedule[i].teacher;
            }
        }
        if (maxLessons > 0) {
            cout << "День тижня: " << days[d] << endl << " Прізвище вчителя: " << bestTeacher << endl << " Кількість уроків: " << maxLessons << endl;
        }
    }
};
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int N = 12;
    lessons schedule[N] = {
        {"Понеділок", "14.10.2024", 1, "08:30", "10-А", "Математика",  "201", "Іваненко"},
        {"Понеділок", "14.10.2024", 2, "09:25", "11-Б", "Алгебра",     "201", "Іваненко"},
        {"Понеділок", "14.10.2024", 3, "10:20", "9-А",  "Геометрія",   "201", "Іваненко"},
        {"Понеділок", "14.10.2024", 1, "08:30", "9-Б",  "Фізика",      "305", "Петренко"},
        {"Понеділок", "14.10.2024", 2, "09:25", "10-А", "Фізика",      "305", "Петренко"},
	{"Понеділок", "14.10.2024", 2, "09:25", "10-В", "Інформатика", "305", "Сидоренко"},

        {"Вівторок",  "15.10.2024", 1, "08:30", "8-А",  "Інформатика", "104", "Сидоренко"},
        {"Вівторок",  "15.10.2024", 2, "09:25", "9-А",  "Інформатика", "104", "Сидоренко"},
        {"Вівторок",  "15.10.2024", 3, "10:20", "10-Б", "Інформатика", "104", "Сидоренко"},
        {"Вівторок",  "15.10.2024", 4, "11:25", "11-А", "Математика",  "201", "Іваненко"},
	{"Вівторок",  "15.10.2024", 2, "9:25", "8-А",   "Фізика",      "305", "Петренко"},

        {"Середа",    "16.10.2024", 1, "08:30", "7-А",  "Фізика",      "305", "Петренко"},
        {"Середа",    "16.10.2024", 2, "09:25", "8-Б",  "Фізика",      "305", "Петренко"},
        {"Середа",    "16.10.2024", 3, "10:20", "10-А", "Інформатика", "104", "Сидоренко"},
	{"Середа",    "16.10.2024", 4, "11:25", "11-А", "Інформатика", "104", "Сидоренко"},
	{"Середа",    "16.10.2024", 2, "09:25", "11-А", "Математика",  "201", "Іваненко"},
    };

    string targetDay;
    cout << "Введіть день тижня для пошуку розкладу (Понеділок, Вівторок, Середа): ";
    cin >> targetDay;
	string targetTeacher;
	cout << "Введіть прізвище вчителя для пошуку розкладу: ";
	cin >> targetTeacher;

	scheduleByDay(schedule, N, targetDay);
	eachTeacher(schedule, N, targetTeacher);
    mostLoadedTeacher(schedule, N);
}
