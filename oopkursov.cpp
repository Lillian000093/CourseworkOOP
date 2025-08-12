#include "oopkursov.h"

unsigned BankDeposit::count = 0;

void MenuAdmin(Bank &B, BankAdmin &A);
void MenuUser(User &U);


int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "ru");
	system("color 70");
	cout << "\nКурсовая работа на тему:\n"
		<< "РАЗРАБОТКА АВТОМАТИЗИРОВАННОЙ СИСТЕМЫ УПРАВЛЕНИЯ БАНКОВСКИМИ ВКЛАДАМИ ФИЗИЧЕСКИХ ЛИЦ\n"
		<< "************************************************************************************\n";
	Bank bank;
	BankAdmin admin(bank);
	while (true) {
		int ch;
		if (admin.password.empty()) {
			cout << "\nПароль администратора не установлен.\nУстановить пароль или выйти?\n--> установить пароль - 1\n--> выйти - 0\nВаш выбор: ";
			ch = ChoiceTipe();
			switch (ch){
			case 1:
				while (true) {
					const string ps = "password.txt";
					ifstream file1(ps);
					if (!isOpenFile(ps)) {
						file1.close();
						ofstream file2(ps);
						cout << "Введите пароль: ";
						string pswd;
						cin >> pswd;
						for (int i = 0; i < pswd.size(); i++) {
							admin.password += pswd[i];
							admin.password += ".";
						}
						file2 << admin.password;
						cout << "\nПароль сохранён.\n";
						file2.close();
					}
					else {
						cout << "\nОшибка.\nВыход.\n";
						exit(0);
					}
					break;
				}
				break;
			case 0:
				cout << "\n\nВыход из работы.\n";
				return 0;
			default:
				cout << "\nНесуществующий выбор.\nВыход.\n";
				exit(0);
				break;
			}
		}
		cout << endl << "\nВыберите роль (или выход):\nАдминистратор - 1\nПользователь - 2\nВыход - 0\nВаш выбор: ";
		ch = ChoiceTipe();
		switch (ch) {
		case 1:
			cout << "\nВход как Администратор.";
			if (admin.Access()) {
				cout << "\nДоступ получен.";
				MenuAdmin(bank, admin);
			}
			else
				cout << "\nДоступ отсутствует.";
			break;
		case 2:
			if (bank.users.empty()) {
				cout << "\nПользователей нет.\nДобавьте их через Администратора банка.";
				break;
			}
			bank.ShowUsers();
			int ind;
			do {
				cout << "\nВыберите пользователя (по индексу): ";
				ind = ChoiceTipe();
				if (ind<1 || ind>bank.users.size())
					cout << "\nНесуществующий индекс.";
			} while (ind<1 || ind>bank.users.size());
			ind--;
			cout << "\nВход как Пользователь.";
			MenuUser(*bank.users[ind]);
			break;
		case 0:
			cout << "\n\nВыход из работы.\n";
			return 0;
		default:
			cout << "\nНесуществующий выбор.";
			break;
		}
	}
}

void MenuAdmin(Bank& B, BankAdmin& A)
{
	while (true) {
		cout << "\n\nАдминистратор.\n1 --> Добавить\n2 --> Удалить\n3 --> Редактирование администратора\n4 --> Редактирование типа вклада"
			<< "\n5 --> Сортировать типы вкладов по проценту\n6 --> Найти тип вклада по названию\n7 --> Вывести информацию\n8 --> Запись в файлы\n9 --> Отчистка файлов\n0 --> Выход в меню ролей\nВаш выбор: ";
		int ch1 = ChoiceTipe(), ch2;
		switch (ch1){
		case 1:
			cout << "\n1. Добавить тип вклада\n2. Добавить пользователя\n3. Добавить вклад пользователю\nВаш выбор: ";
			ch2 = ChoiceTipe();
			switch (ch2)
			{
			case 1:
				A.Add(B, 1);
				break;
			case 2:
				A.Add(B, 2);
				break;
			case 3:
				A.Add(B, 3);
				break;
			default:
				cout << "\nНесуществующий выбор.";
				break;
			}
			break;
		case 2:
			cout << "\n1. Удалить тип вклада\n2. Удалить пользователя\n3. Удалить вклад пользователя\nВаш выбор: ";
			ch2 = ChoiceTipe();
			switch (ch2)
			{
			case 1:
				A.DelDepisit(B);
				break;
			case 2:
				A.DelUser(B);
				break;
			case 3:
				A.DelUserDeposit(B);
				break;
			default:
				cout << "\nНесуществующий выбор.";
				break;
			}
			break;
		case 3:
			A.Redact();
			break;
		case 4:
			A.Redact(B);
			break;
		case 5:
			A.Sort(B);
			break;
		case 6:
			A.Serch(B);
			break;
		case 7:
			A.Show(B);
			break;
		case 8:
			A.TextInfo(B);
			break;
		case 9:
			CrearFile("password.txt");
			CrearFile("Bank.txt");
			CrearFile("Users.txt");
			CrearFile("Deposits.txt");
			CrearFile("UsersDeposits.txt");
			A.password.clear();
			cout << "\nФайлы отчищены.\n\n";
			break;
		case 0:
			return;
		default:
			cout << "\nНесуществующий выбор.";
			break;
		}
	}
}

void MenuUser(User &U)
{
	while (true) {
		cout << "\n\nПользователь.\n1 --> Показать информацию о пользователе\n2 --> Пополнить баланс\n3 --> Сортировать вклады пользователя (по длительности)\n"
			<<"4 --> Поиск вкладов пользователя (по длительности)\n5 --> Получить квитанцию\n0 --> Выход в меню ролей\nВаш выбор: ";
		int ch = ChoiceTipe();
		switch (ch) {
		case 1:
			U.Show();
			break;
		case 2:
			U.Redact();
			break;
		case 3:
			U.Sort();
			break;
		case 4:
			U.Serch();
			break;
		case 5:
			U.TextChek();
			break;
		case 0:
			return;
		default:
			cout << "\nНесуществующий выбор.";
			break;
		}
	}
}