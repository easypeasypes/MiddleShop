#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };

size_t* userId = new size_t[userSize] {0, 1, 2};
double* salesArr = new double[userSize] {};
double* fineArr = new double[userSize] {};
size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 16;
size_t minPass = 8;
bool isSetCreated = false;
std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;
void ShowUsers(int mode){
	if (mode == 0) {
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t\t" << std::setw(statusArr[0].size() + 2) << L"Роль\t" << L"Продажи\t\t" << L"Штрафы\n\n";
		for (size_t i = 0; i < userSize; i++){
			std::wcout << userId[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 2) << statusArr[i]
				<< L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t" << fineArr[i] << L"\n";
		}
		std::wstring string;
		std::wcout << L"\nНажмите любую клавишу чтобы выйти";
		Getline(string);
	}
	else if (mode == 1) {
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t\t" << std::setw(statusArr[0].size() + 2) << L"Роль\t" << L"Продажи\t\t" << L"Штрафы\n\n";
		for (size_t i = 1; i < userSize; i++) {
			std::wcout << userId[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 2) << statusArr[i]
				<< L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t" << fineArr[i] << L"\n";
		}
		std::wcout << "\n\n";
	}
}
void ChangeAccounts() {
	if (!isSetCreated) {
		CreateSet();
	}
	std::wstring choose;
	while (true) {
		system("cls");
		std::wcout << L"\n\n\t\tРедактирование учётных записей\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить логин\n";
		std::wcout << L"4 - Изменить уровень доступа\n";
		std::wcout << L"5 - Удалить пользователя\n";
		std::wcout << L"6 - Редактировать премии и штрафы сотрудничества\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);
		if (choose == L"1") {
			CreateNewAccount();
		}
		else if (choose == L"2") {
			ShowUsers();
		}
		else if (choose == L"3") {
			ChangePass();
		}
		else if (choose == L"4") {
			ChangeStatus();
		}
		else if (choose == L"5") {
			DeleteAccount();
		}
		else if (choose == L"6") {

		}
		else if (choose == L"0") {
			std::wcout << L"Выход из настроек админа\n\n";
			Sleep(1500);
			break;
		}
		else {
			Err();
		}
	}
}
void CreateNewAccount() {
	std::wstring chooseLogin, choosePass, chooseStatus, choose;
	while (true) {
		while (true) {
			system("cls");
			std::wcout << L"Введите логин для нового пользователя или \"exit\" для выхода: ";
			Getline(chooseLogin);
			if (chooseLogin == L"exit" || chooseLogin == L"Exit") {
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}
			if (CheckLogin(chooseLogin)) {
				break;
			}
		}
		while (true) {
			system("cls");
			std::wcout << L"Введите пароль для нового пользователя или \"exit\" для выхода: ";
			Getline(choosePass);
			if (choosePass == L"exit" || choosePass == L"Exit") {
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}
			if (CheckLogin(choosePass)) {
				break;
			}
		}
		while (true) {
			system("cls");
			std::wcout << L"Введите логин для нового пользователя или \"exit\" для выхода: \n\n";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n\n";
			std::wcout << L"Ввод: ";
			Getline(choose);
			if (choose == L"exit" || choose == L"Exit") {
				std::wcout << L"Отмена создания учётной записи\n\n";
				Sleep(1500);
				return;
			}
			if (choose == L"1") {
				chooseStatus = L"User";
				break;
			}
			else if (choose == L"2") {
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0]) {
					chooseStatus = L"Admin";
					break;
				}
				else {
					Err();
				}
			}
			else {
				Err();
			}
		}
		while (true) {
			system("cls");
			std::wcout << L"Логин: " << chooseLogin << L"\n";
			std::wcout << L"Пароль: " << choosePass << L"\n";
			std::wcout << L"Роль: " << chooseStatus << L"\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Отмена\n\nВвод: ";
			Getline(choose);
			if (choose == L"1") {
				std::wcout << L"Создание аккаунта";
				for (size_t i = 0; i < 3; i++){
					Sleep(650);
					std::wcout << L" .";
				}
				Sleep(650);
				ArrPushBack(userId, userSize);
				ArrPushBack(loginArr, userSize);
				ArrPushBack(passArr, userSize);
				ArrPushBack(statusArr, userSize);
				ArrPushBack(fineArr, userSize);
				ArrPushBack(salesArr, userSize);
				userSize++;
				userId[userSize - 1] = userSize - 1;
				loginArr[userSize - 1] = chooseLogin;
				passArr[userSize - 1] = choosePass ;
				statusArr[userSize - 1] = chooseStatus;
				fineArr[userSize - 1] = 0.0;
				salesArr[userSize - 1] = 0.0;
				std::wcout << L"\n\nУчётная запись создана\n\n";
				Sleep(1500);
				break;
			}
			else if (choose == L"2") {
				std::wcout << L"Отмена создания учётной записи\n";
				Sleep(1500);
				break;
			}
			else {
				Err();
			}
		}
	}
}
bool CheckLogin(const std::wstring& login) {
		if (login.size() < minLogin || login.size() > maxLogin) {
				std::wcout << L"Ошибка длины логина! Допустимо от " << minLogin << L" до " << maxLogin << L" символов \n\n";
				Sleep(1500);
				return false;
			}
		if (!IsNotSame(login, loginArr, userSize)) {
				std::wcout << L"Такой пользователь уже создан\n\n";
				Sleep(1500);
				return false;
			}
			int count = 0;
		for (size_t i = 0; i < login.size(); i++) {
				if (!loginSymbols.count(login[i])) {
					std::wcout << L"Некорректные символ в логине\nДопустимые символы: A-Z, a-z, 0-9\n\n";
					Sleep(1400);
					return false;
				}
				if (!std::iswdigit(login[i]) && count < 5) {
					count++;
				}
			}
		if (count >= 4) {
				return true;
			}
		else {
				std::wcout << L"Слишком мало буквенных символов! Минимум 4 символа верхнего или нижнего регистров!\n\n";
				Sleep(1600);
				return false;
		}
	}
bool CheckPass(const std::wstring& pass) {
	if (pass.size() < minPass || pass.size() > maxPass) {
		std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass << L" до " << maxPass << L" символов \n\n";
		Sleep(1500);
		return false;
	}
	if (!IsNotSame(pass, passArr, userSize)) {
		std::wcout << L"Такой пароль уже создан\n\n";
		Sleep(1500);
		return false;
	}
	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;
	for (size_t i = 0; i < pass.size(); i++) {
		if (!passSymbols.count(pass[i])) {
			std::wcout << L"Некорректные символ в логине\nДопустимые символы: A-Z, a-z, 0-9 и спец символы\n\n";
			Sleep(1400);
			return false;
		}
		if (std::iswdigit(pass[i]) && numberCount < 2) {
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterCapCount < 1) {
			letterCapCount++;
		}
		else if (pass[i] >= L'a' && pass[i] <= L'z' && letterCapCount < 4) {
			letterCount++;
		}
		else {
			symbolCount++;
		}
	}
	if (symbolCount > 0 && letterCount > 3 && letterCapCount > 0 && numberCount > 1) {
		return true;
	}
	else {
		std::wcout << L"Некорректный пароль! Минимальные требования:\nЦифры - 2 и более\nНижний регистр - 4 и более\nВерхний регистр букв - 1 и более\nСпециальные символы - 1 и более\n\n";
		Sleep(6000);
		return false;
	}
}
void CreateSet() {
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymbols.insert(i);
	}	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'~'; i++)
	{
		passSymbols.insert(i);
	}
	isSetCreated = true;
}
void ChangePass() {
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;
	while (true) {
		if (currentStatus == L"SuperAdmin") {
			ShowUsers();
		}
		else if (currentStatus == L"Admin") {
			ShowUsers(1);
		}
		else {
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit") {
			std::wcout << L"Отмена смены пароля\n\n";
			Sleep(1500);
			return;
		}
		if (currentStatus == L"SuperAdmin" && IsNumber(chooseId)) {
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1) {
				Err(); continue;
			}
		}
		else if (currentStatus == L"SuperAdmin" && IsNumber(chooseId)) {
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1) {
				Err(); continue;
			}
		}
		else {
			continue;
		}
		system("cls");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Подтвердите новый пароль: ";
		Getline(verifyPass);
		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass) {
			while (true) {
				system("cls");
				std::wcout << passArr[id] << L" -----> " << newPass << L"\n\n";
				std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\nВвод: ";
				Getline(choose);
				if (choose == L"1") {
					std::wcout << L"Успешное изменение пароля\n\n";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}
				else if (choose == L"2") {
					std::wcout << L"Отмена изменения пароля\n";
					Sleep(1500);
					break;
				}
				else {
					Err();
				}
			}
		}
	}
}
void ChangeStatus() {
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;
	while (true) {
		if (currentStatus != L"SuperAdmin") {
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit") {
			std::wcout << L"Отмена изменения роли\n\n";
			Sleep(1500);
			return;
		}
		if (IsNumber(chooseId)) {
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1) {
				Err();
			}
			else {
				while (true) {
					system("cls");
					std::wcout << L"Введите логин для пользователя или \"exit\" для выхода: \n\n";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n\n";
					std::wcout << L"Ввод: ";
					Getline(choose);
					if (choose == L"exit" || choose == L"Exit") {
						std::wcout << L"Отмена изменения роли в магазине\n\n";
						Sleep(1500);
						return;
					}
					if (choose == L"1") {
						chooseStatus = L"User";
						break;
					}
					else if (choose == L"2") {
						std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
						Getline(choose);
						if (choose == passArr[0]) {
							chooseStatus = L"Admin";
							break;
						}
						else {
							Err();
						}
					}
					else {
						Err();
					}
				}
				while (true) {
					system("cls");
					std::wcout << statusArr[id] << L" -----> " << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);
					if (choose == L"1") {
						std::wcout << L"Успешное изменение роли\n\n";
						statusArr[id] = chooseStatus;
						Sleep(1500);
						break;
					}
					else if (choose == L"2") {
						std::wcout << L"Отмена изменения роли\n";
						Sleep(1500);
						break;
					}
					else {
						Err();
					}
				}
			}
		}
	}
}
void DeleteAccount() {
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;
	while (true) {
		ShowUsers(1);
		std::wcout << L"Введите Id пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit") {
			std::wcout << L"Завершение операции изменения товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId)) {
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1) {
				Err();
			}
			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin") {
				std::wcout << L"Вы не можете удалить другого админа\n\n";
				Sleep(1500);
			}
			else {
				while (true) {
				system("cls");
				std::wcout << L"Удалить пользователя " << loginArr[id] << L" ?\nВведите свой пароль или \"exit\" для выхода ";
					Getline(pass);
					if (pass == L"exit" || pass == L"Exit") {
							std::wcout << L"Отмена удаления пользователя\n\n";
							Sleep(1500);
							return;
					}
					std::wcout << L"Повторите ввод пароля: ";
					Getline(verifyPass);
					if (pass == passArr[currentId] && pass == verifyPass) {
						std::wcout << L"Удаление пользователя";
						for (size_t i = 0; i < 3; i++) {
								Sleep(650);
								std::wcout << L" .";
						}
						Sleep(650);
						ArrDeleteByIndex(userId, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);
						ArrDeleteByIndex(salesArr, userSize, id);
						userSize--;
						for (size_t i = 0; i < userSize; i++)
						{
							userId[i] = i;
						}
						if (id < currentId) {
							currentId--;
						}
						std::wcout << L"\n\nАккаунт удалён\n\n";
						Sleep(1500);
						return;
					}
				}
			}
		}
	}
}