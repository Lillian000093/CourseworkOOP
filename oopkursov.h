#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <fstream>
#include <string> 
#include <cstring>
#include<cctype>
#include <vector>
#include <algorithm>
#include <math.h>
#include <typeinfo>
#include <memory>
using namespace std;//пространство имён

//Проверки на открытие и записи в файле, ввод имени файла с проверкой, проверка ввода на символы
bool isFileEmpty(const string& filename) {
	ifstream file(filename);
	if (!file.is_open())
		throw runtime_error("Не удалось открыть файл!");
	return file.peek() == ifstream::traits_type::eof();//контролирования работы с потоком
}
bool isOpenFile(const string& filename) {
	try {//оброботка ошибок
		if (isFileEmpty(filename)) {
			cout << "\nФайл пустой.";
			return false;
		}
		else {
			cout << "\nВ файле есть записи.";
			return true;
		}
	}
	catch (const exception& e) {
		cerr << e.what() << endl;
		return false;
	}
}
string GetString(const string& prompt) {
	string name;
	while (true) {
		cout << prompt;
		getline(cin, name);
		if (!name.empty() && name.length() <= 25) {
			break;
		}
		cout << "Ошибка: строка должна содержать от 1 до 25 символов. Пожалуйста, попробуйте снова.\n";
	}
	return name;
}
string ForFile() {

	string filename = GetString("Введите название файла (без .txt): ");
	filename += ".txt";
	return filename;
}
int ChoiceTipe() {
	string choice;
	getline(cin >> ws, choice);
	while (isdigit(choice[0]) == 0 || choice.length() > 1) {
		cout << setw(7) << "\nНе существующий символ.\nНовая попытка." << endl << "Ваш выбор: ";
		cin >> ws >> choice;
		cin.ignore(1);
	}
	int ch = stoi(choice);
	return ch;
};
void CrearFile(const string& filename) {
	ofstream file(filename, ios::trunc);
	if (file.is_open())
		file.close();
}

//родитель, абстрактный с виртуальными методами
class Person {
public:
	virtual void Show() = 0;
	virtual void Redact() = 0;
};
//статич. метод и поле
class BankDeposit {
public:
	string depositName;
	double percent;
	static unsigned count;//статич. поле

	BankDeposit() {
		cout << "\nВведите название типа вклада: ";
		cin >> depositName;
		do {
			cout << "\nВведите процентную ставку (1-100 %): ";
			cin>>percent;
		} while (percent < 1 || percent>100);
		count++;
		cout << "\nТип вклада установлен.";
	};
	BankDeposit(double pr, string name) {
		this->percent = pr;
		this->depositName = name;
		while (percent < 1 || percent>100)
		{
			cout << "\nЗначение процентной ставки должно быть 1-100 %. Введите заного: ";
			cin >> percent;
		}
		count++;
		cout << "\nТип вклада установлен.";
	};
	~BankDeposit() { cout << "\nТип вклада удалён.\n"; };
	void Redact() {
		cout << "\nВыберите позицию для редактирования: 1 - название, 2 - процентная ставка.\nВаш выбор: ";
		int choice = ChoiceTipe();
		switch (choice)
		{
		case 1:
			cout << "Введите название типа вклада: ";
			cin >> depositName;
			break;
		case 2:
			cout << "Введите процентную ставку (%): ";
			cin >> percent;
			break;
		default:
			cout << "Несуществующее значение.\n";
			break;
		}
	};
	void Show() {
		cout << "\nНазвание типа вклада: " << depositName << ", Процент (%): " << percent << endl;
		Count();
	};
	static void Count()//статич. метод
	{
		cout << "Существует " << count << " видов вкладов." << std::endl;
	}

	friend bool operator<(BankDeposit& obj1, BankDeposit& obj2) {
		return obj1.percent < obj2.percent;
	};
	friend bool operator>(BankDeposit& obj1, BankDeposit& obj2) {
		return obj1.percent > obj2.percent;
	};
	friend bool operator==(BankDeposit& obj1, BankDeposit& obj2) {
		return obj1.percent == obj2.percent;
	};
	friend bool operator!=(BankDeposit& obj1, BankDeposit& obj2) {
		return obj1.percent != obj2.percent;
	};
};

//смартпоинтер, друж. ф., переопр. опер., парам. по ссылке
class UserDeposit {
public:
	int cash;
	int years;
	shared_ptr<BankDeposit> deposit;//смартпоинтер
	
	UserDeposit(int money, int time, BankDeposit* dep) {
		cash = money;
		years = time;
		this->deposit = make_shared<BankDeposit>(dep->percent, dep->depositName);
		cout << "\nВклад добален.";
	};
	UserDeposit(int money, int time, double pr, string nm) {//парам. по значению, перегр. мет.
		cash = money;
		years = time;
		this->deposit = make_shared<BankDeposit>(pr, nm);//встр. функц.
		cout << "\nВклад добален.";
	};
	~UserDeposit() { cout << "\nВклад удалён.\n"; }; 
	void SumCash() {
		double sumcash = cash;
		for (int i = 0; i < years; i++)
			sumcash += sumcash * deposit->percent * 0.01;
		cout << sumcash;
	};
	void Show() {
		cout << "\nВложенная сумма (BYN): " << cash << "\nСрок действия вклада (г.): " << years << "\nНазвание вклада: " << deposit->depositName << "\nПроцент вклада (%): " << deposit->percent;
	};
	//друж. ф., переопр. опер., парам. по ссылке:
	friend bool operator<(UserDeposit& obj1, UserDeposit& obj2) {
		return obj1.years < obj2.years;
	};
	friend bool operator>(UserDeposit& obj1, UserDeposit& obj2) {
		return obj1.years > obj2.years;
	};
	friend bool operator==(UserDeposit& obj1, UserDeposit& obj2) {
		return obj1.years == obj2.years;
	};
	friend bool operator!=(UserDeposit& obj1, UserDeposit& obj2) {
		return obj1.years != obj2.years;
	};
};

//наследование, полиморфизм, переопр. ф., дин. выд. пам.
class User: public Person {
public:
	string userName;
	double balance;
	vector<UserDeposit*> userdeposits;//дин. выд. пам.

	User() {
		cout << "\nВведите имя пользователя: ";
		cin >> userName;
		do {
			cout << "Введите баланс пользователя (min - 3, max-10000) (BYN): ";
			cin>> balance;
		} while (balance < 3 || balance>10000);
		cout << "\nПользователь добавлен.";
	};
	User(string nm, double bl) {
		this->userName = nm;
		this->balance = bl;
		cout << "\nПользователь добавлен.";
	};
	void Show() {//переопр. ф.
		cout << "\nИмя пользователя: "<< userName;
		cout << "\nБаланс (BYN): "<< balance;
		cout << "\nВклады:\n";
		if (userdeposits.empty()) {
			cout << "\nВкладов нет.";
			return;
		}
		for (int i = 0; i < userdeposits.size(); i++) {
			cout << endl << i + 1 << ".\nСумма вклада (BYN): " << userdeposits[i]->cash << "\nСрок (г.): " << userdeposits[i]->years
				<< "\nНазвание типа вклада: " << userdeposits[i]->deposit->depositName << "\nПроцент (%): " << userdeposits[i]->deposit->percent;
		}
	};
	void Redact() {//переопр. ф.
		int sum;
		do {
			cout << "\nВведите сумму пополнения (min - 3, max-10000) (BYN): ";
			cin>>sum;
		} while (sum<3||sum>10000);
		balance += sum;
		cout << "\nБаланс пользователя (BYN): " << balance;
	};
	void Sort() {
		if (userdeposits.empty()) {
			cout << "\nВкладов нет.";
			return;
		}
		sort(userdeposits.begin(), userdeposits.end(), [](UserDeposit* o1, UserDeposit* o2) {
			return *o1 < *o2;
			});
		cout << "\nВклады пользователя отсортированны.";
	};
	void Serch() {
		if (userdeposits.empty()) {
			cout << "\nВкладов нет.";
			return;
		}
		int tm;
		do {
			cout << "\nВведите продолжительность вклада (min - 1, max - 5) (г.): ";
			cin>>tm;
		} while (tm < 1 || tm>5);
		cout << "\nИскомые вкладов:\n"
			<< "|--------------------+-------------------+-----------------+--------------|\n"
			<< "|    Название типа   | Процентная ставка |   Сумма (BYN)   | Длительность |\n"
			<< "|--------------------|-------------------|-----------------|--------------|";
		for (int i = 0; i < userdeposits.size(); i++)
			if (userdeposits[i]->years == tm)
				cout << "\n|" << setw(17) << userdeposits[i]->deposit->depositName<<setw(4) << "|" << setw(17) << userdeposits[i]->deposit->percent<<setw(3) << "|" 
				<< setw(13) << userdeposits[i]->cash << setw(5)<< "|" << setw(9) << userdeposits[i]->years << setw(6) << "|";
		cout << "\n|--------------------+-------------------+-----------------+--------------|\n";
	};
	void TextChek() {
		const string filename = ForFile();
		ofstream file(filename);
		int sum = 0;
		if (file.is_open()) {
			file << "Квитанция\n***********************************************************************\n"
				<< "\nПользователь " << userName << " имеет: баланс - " << balance << " BYN, количество вкладов - " << userdeposits.size() << ".\n"
				<< "***********************************************************************";
			if (!userdeposits.empty()) {
				for (int i = 0; i < userdeposits.size(); i++) {
					file << "\nВклад" << i + 1 << ": название вклада - " << userdeposits[i]->deposit->depositName << ", процент - " << userdeposits[i]->deposit->percent
						<< "%, сумма - " << userdeposits[i]->cash << "BYN, срок - " << userdeposits[i]->years
						<< "г.\n***********************************************************************";
					sum += userdeposits[i]->cash;
				}
			}
			file << "\nОбщая сумма вкладов:" << setw(40) << sum << "BYN";
		}
	};
	~User() {
		if (!userdeposits.empty())
			userdeposits.clear();
		cout << "\nПользователь удалён.\n"; 
	};

};

//перегрузки операторов ввода/вывода
class Bank {
public:
	string bankname;
	double fund;
	vector<BankDeposit*> deposits;
	vector<User*> users;

	Bank() {
		ifstream file;
		file.open("Bank.txt");
		if (isOpenFile("Bank.txt")) {
			file >> bankname >> fund;
			cout << "\nДанные о банке записаны.";
		}
		else {
			cout << "\nДанных нет.";
			file.close();
			cout << "\nВведите название банка: ";
			cin >> bankname;
			fund = 0;
		}
		cout << "\nБанк определён.\n";
	};
	void Show() {
		cout << "\nНаименование банка: " << bankname << "\nКапитал (BYN): " << fund;
		ShowBankDeposits();
		ShowUsers();
	};
	void ShowUsers() {
		cout << "\nПользователи:\n"
			<< "|-------+--------------------+-------------------+-------------------|\n"
			<< "| Номер |        Имя         |   Баланс (BYN)    |   Колич.вкладов   |\n"
			<< "|-------|--------------------|-------------------|-------------------|";
		for (int i = 0; i < users.size(); i++)
			cout << "\n|" << setw(6) << i + 1 << setw(2) << "|" << setw(18) << users[i]->userName << setw(3)<< "|" << setw(13) << users[i]->balance << setw(7) << "|" << setw(13) 
			<< users[i]->userdeposits.size() << setw(7) << "|";
		cout<< "\n|-------+--------------------+-------------------+-------------------|\n";
	};
	void ShowBankDeposits() {
		cout << "\nТипы вкладов:\n"
			<< "|-------+--------------------+-------------------|\n"
			<< "| Номер |      Название      | Процентная ставка |\n"
			<< "|-------|--------------------|-------------------|";
		for (int i = 0; i < deposits.size(); i++)
			cout << "\n|" << setw(5) << i + 1 << setw(3) << "|" << setw(17) << deposits[i]->depositName<<setw(4) << "|" << setw(13) << deposits[i]->percent << setw(2) << "%" << setw(5) << "|";
		cout << "\n|-------+--------------------+-------------------|\n";
	};
	void TextInfo() {
		ofstream file("Bank.txt");
		if (file.is_open()) {
			file << bankname << " " << fund << " " << deposits.size() << " " << users.size();
			for (int i = 0; i < users.size(); i++)
				file << " " << users[i]->userdeposits.size();
			cout << "\nДанные о банке записаны.";
		}
		else
			cout << "\nОшибка открытия файда.";
	};
	void TextU() {
		ofstream file("Users.txt");
		if (file.is_open()) {
			for (int i = 0; i < users.size(); i++)
				file << users[i]->userName << " " << users[i]->balance << endl;
			cout << "\nДанные о пользователях записаны.";
		}
		else
			cout << "\nОшибка открытия файда.";
	};
	void TextD() {
		ofstream file("Deposits.txt");
		if (file.is_open()) {
			for (int i = 0; i < deposits.size(); i++) {
				file << deposits[i]->depositName << " " << deposits[i]->percent << endl;
				deposits[i]->count--;
			}
			cout << "\nДанные о типах вкладов записаны.";
		}
		else
			cout << "\nОшибка открытия файда.";
	};
	void TextUD() {
		ofstream file("UsersDeposits.txt");
		if (file.is_open()) {
			for (int i = 0; i < users.size(); i++)
				for (int j = 0; j < users[i]->userdeposits.size(); j++)
					file << users[i]->userdeposits[j]->cash << " " << users[i]->userdeposits[j]->years << " " << users[i]->userdeposits[j]->deposit->depositName
					<< " " << users[i]->userdeposits[j]->deposit->percent << endl;
			cout << "\nДанные о пользовательских вкладах записаны.";
		}
		else
			cout << "\nОшибка открытия файда.";
	};
	template <typename Vector>//шаблон
	void Del(vector<Vector>& vec, int num) {
		vec.erase(vec.begin() + num);
	};
	~Bank() {
		if (!deposits.empty())
			deposits.clear();
		if (!users.empty()) {
			for (int i = 0; i < users.size(); i++)
				if (!users[i]->userdeposits.empty())
					users[i]->userdeposits.clear();
			users.clear();
		}
		cout << "Банк удалён.\n";
	}
	//перегрузки операторов ввода/вывода
	friend ostream& operator<<(ostream& os, Bank& obj) {
		os << "Название банка: " << obj.bankname;
		return os;
	};
	friend istream& operator>>(istream& is, Bank& obj) {
		cout << "Введите название банка: ";
		is >> obj.bankname;
		return is;
	};
};

//наследование, полиморфизм, переопр. ф. и мет.
class BankAdmin : public Person {
public:
	string adminName;
	string password;
	
	BankAdmin(Bank &obj) {
		cout << "\nВведите имя администратора: ";
		cin >> adminName;
		const string ps = "password.txt";
		ifstream file(ps);
		if (isOpenFile(ps)) {
			file >> password;
			cout << "\nПароль сохранён.\n";
			file.close();
		}
		else {
			ofstream file2(ps);
			cout << "Введите пароль: ";
			string pswd;
			cin >> pswd;
			for (int i = 0; i < pswd.size(); i++) {
				password += pswd[i];
				password += ".";
			}
			file2 << password;
			cout << "\nПароль сохранён.\n";
			file2.close();
		}
		ReadInfo(obj);
	}
	
	bool Access() {
		ifstream file("password.txt");
		string pswd1, pswd2;
		cout << "\nВведите пароль: ";
		cin >> pswd1;
		for (int i = 0; i < pswd1.size(); i++) {
			pswd2 += pswd1[i];
			pswd2 += ".";
		}
		if (pswd2 == password) {
			cout << "\nУспешный вход.\nПравильный пароль.";
			return true;
		}
		else {
			cout << "\nНе удалось войти.\nНеправильный пароль.";
			return false;
		}

	};
	void Add(Bank& obj, int ch) {
		switch (ch)
		{
		case 1:
			obj.deposits.push_back(new BankDeposit);
			break;
		case 2:
			obj.users.push_back(new User);
			break;
		case 3:
			if (obj.deposits.empty() || obj.users.empty()) {
				cout << "\nНет подходящего пользователя или вклада.";
				return;
			}
			int num1, num2, m, t;
			obj.ShowUsers();
			do {
				cout << "\nУкажите номер пользователя: ";
				cin>>num1;
			} while (num1<1 || num1>obj.users.size());
			num1--;
			if (obj.users[num1]->balance < 10) {
				cout << "\nНедостаточно средств.\n";
				return;
			}
			obj.ShowBankDeposits();
			do {
				cout << "\nУкажите номер типа вклада: ";
				cin>>num2;
			} while (num2<1 || num2>obj.deposits.size());
			num2--;
			do {
				cout << "\nУкажите сумму вклада (10-1000 BYN): ";
				cin>>m;
			} while (m<10||m>1000);
			if (m > obj.users[num1]->balance) {
				cout << "\nНедостаточно средст.\nВыход.\n";
				return;
			}
			obj.fund += m;
			obj.users[num1]->balance -= m;
			do {
				cout << "\nУкажите срок длительности вклада (г.): ";
				cin>>t;
			} while (t<1||t>5);
			obj.users[num1]->userdeposits.push_back(new UserDeposit(m, t, obj.deposits[num2]));
			break;
		default:
			cout << "\nНесуществующий выбор.";
			break;
		}
	};
	void DelUser(Bank& obj) {
		if (obj.users.empty()) {
			cout << "\nНет пользователей.";
			return;
		}
		int num1, ch;
		double m = 0;
		obj.ShowUsers();
		do {
			cout << "\nУкажите номер пользователя для удаления: ";
			cin>>num1;
		} while (num1<1 || num1>obj.users.size());
		num1--;
		if (obj.users[num1]->userdeposits.empty()) {
			obj.users.erase(obj.users.begin() + num1);
			cout << "\nПользователь удалён.";
			return;
		}
		cout << "\nДосрочное закрытие вклада?\nда - 1\nнет - 0";
		while (true) {
			cout << "\nОтвет: ";
			ch = ChoiceTipe();
			switch (ch) {
			case 1:
				for (int j = 0; j < obj.users[num1]->userdeposits.size(); j++)
					m += obj.users[num1]->userdeposits[j]->cash - obj.users[num1]->userdeposits[j]->cash * obj.users[num1]->userdeposits[j]->deposit->percent * 0.01;
				obj.users[num1]->balance += m;
				obj.fund -= m;
				if (!obj.users[num1]->userdeposits.empty())
					obj.users[num1]->userdeposits.clear();
				obj.users.erase(obj.users.begin() + num1);
				cout << "\nСумма с учётом процентов возвращена.";
				break;
			case 0:
				for (int j = 0; j < obj.users[num1]->userdeposits.size(); j++)
					m += obj.users[num1]->userdeposits[j]->cash + obj.users[num1]->userdeposits[j]->cash * obj.users[num1]->userdeposits[j]->deposit->percent * 0.01;
				obj.users[num1]->balance += m;
				obj.fund -= m;
				if (!obj.users[num1]->userdeposits.empty())
					obj.users[num1]->userdeposits.clear();
				obj.users.erase(obj.users.begin() + num1);
				cout << "\nСумма с учётом процентов возвращена.";
				break;
			default:
				cout << "\nНесуществующий выбор.";
				break;
			}
			break;
		}
	};
	void DelDepisit(Bank& obj) {
		if (obj.deposits.empty()) {
			cout << "\nНет типов вкладов.";
			return;
		}
		obj.ShowBankDeposits();
		int num;
		do {
			cout << "\nВыберите тип вклада для удаления: ";
			cin>>num;
		} while (num<1 || num>obj.deposits.size());
		num--;
		obj.Del(obj.deposits, num);
	};
	void DelUserDeposit(Bank& obj) {
		if (obj.users.empty()) {
			cout << "\nНет пользователей.";
			return;
		}
		obj.ShowUsers();
		int num1, num2, ch;
		do {
			cout << "\nВыберите пользователя для удаления вклада: ";
			cin>>num1;
		} while (num1<1 || num1>obj.users.size());
		num1--;
		if (obj.users[num1]->userdeposits.empty()) {
			cout << "\nНет вкладов.";
			return;
		}
		obj.users[num1]->Show();
		do {
			cout << "\nВыберите вклад для удаления: ";
			cin>>num2;
		} while (num2<1 || num2>obj.users[num1]->userdeposits.size());
		num2--;
		cout << "\nДосрочное закрытие вклада?\nда - 1\nнет - 0";
		while (true) {
			double m = 0;
			cout << "\nОтвет: ";
			ch = ChoiceTipe();
			switch (ch) {
			case 1:
				m += obj.users[num1]->userdeposits[num2]->cash - obj.users[num1]->userdeposits[num2]->cash * obj.users[num1]->userdeposits[num2]->deposit->percent * 0.01;
				obj.users[num1]->balance += m;
				obj.fund -= m;
				obj.users[num1]->userdeposits.erase(obj.users[num1]->userdeposits.begin() + num2);
				cout << "\nСумма с учётом процентов возвращена.";
				break;
			case 0:
				m += obj.users[num1]->userdeposits[num2]->cash + obj.users[num1]->userdeposits[num2]->cash * obj.users[num1]->userdeposits[num2]->deposit->percent * 0.01;
				obj.users[num1]->balance += m;
				obj.fund -= m;
				obj.users[num1]->userdeposits.erase(obj.users[num1]->userdeposits.begin() + num2);
				cout << "\nСумма с учётом процентов возвращена.";
				break;
			default:
				cout << "\nНесуществующий выбор.";
				break;
			}
			break;
		}
	};
	void Redact() {//переопр. ф.
		cout << "\nВведите имя администратора: ";
		cin >> adminName;
	};
	void Redact(Bank& obj) {
		if (obj.deposits.empty()) {
			cout << "\nНет типов вкладов.";
			return;
		}
		obj.ShowBankDeposits();
		int num;
		do {
			cout << "Выберите номер типа вклада для редактирования: ";
			cin>>num;
		} while (num<1 || num>obj.deposits.size());
		num--;
		obj.deposits[num]->Redact();
		cout << "\nРедактирование завершенно.";
	};
	void Sort(Bank& obj) {
		if (obj.deposits.empty()) {
			cout << "\nНет типов вкладов.";
			return;
		}
		sort(obj.deposits.begin(), obj.deposits.end(), [](BankDeposit* o1, BankDeposit* o2) {
			return *o1 < *o2;
			});
		cout << "\nТипы вкладов отсортированны.";
	};
	void Serch(Bank& obj) {
		if (obj.deposits.empty()) {
			cout << "\nНет типов вкладов.";
			return;
		}
		cout << "\nВведите название вклада:";
		string namefkl;
		cin >> namefkl;
		for(int i=0;i< obj.deposits.size();i++)
			if (obj.deposits[i]->depositName == namefkl) 
				cout << "\nИскомый вклад:" << setw(4) << "Имя вклада: " << obj.deposits[i]->depositName << ", Процент (%): " << obj.deposits[i]->percent;
	};
	void Show() { cout << "\nИмя Администратора: " << adminName; };//переопр. ф.
	void Show(Bank& obj) {//перегр. мет.
		BankAdmin::Show();
		obj.Show();
	};
	void TextInfo(Bank& obj) {
		ofstream file;
		obj.TextInfo();
		if (!obj.users.empty()) {
			obj.TextU();
			obj.TextUD();
		}
		if (!obj.deposits.empty())
			obj.TextD();
	};
	void ReadInfo(Bank& obj) {
		ifstream file; 
		file.open("Bank.txt");
		int nD, nU, n;
		vector<int> nUD;
		if (isOpenFile("Bank.txt")) {
			file >> obj.bankname >> obj.fund >> nD >> nU;
			for (int i = 0; i < nU; i++) {
				file >> n;
				nUD.push_back(n);
			}
			cout << "\nДанные о банке записаны.";
		}
		else {
			cout << "\nДанных нет.";
			return;
		}
		file.close();
		file.open("Deposits.txt");
		string nm;
		int num1, num3;
		double num2;
		if (file.is_open() && nD!=0) {
			for (int i = 0; i < nD; i++) {
				file >> nm >> num2;
				obj.deposits.push_back(new BankDeposit(num2, nm));
			}
			cout << "\nДанные о типах вкладов записаны.";
		}else
			cout<< "\nДанных о типах вкладов - нет.";
		file.close();
		file.open("Users.txt");
		if (file.is_open()&&nU!=0) {
			for (int i = 0; i < nU; i++) {
				file >> nm >> num2;
				obj.users.push_back(new User(nm, num2));
			}
			cout << "\nДанные о пользователях записаны.";
		}
		else {
			file.close();
			cout<< "\nДанные о пользователях и их вкладах нет.";
			return;
		}
		file.close();
		file.open("UsersDeposits.txt");
		if (file.is_open()) {
			for (int i = 0; i < nU; i++) {
				for (int j = 0; j < nUD[i]; j++) {
					file >> num1 >> num3 >> nm >> num2;
					obj.users[i]->userdeposits.push_back(new UserDeposit(num1, num3, num2, nm));
				}
			}
			cout << "\nДанные о пользовательских вкладах записаны.";
		}
		file.close();
	};
	~BankAdmin() { cout << "Администратор удалён.\n"; };
};