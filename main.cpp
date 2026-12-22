#include <iostream>
#include <limits>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#endif

#include "TransportCompany.h"
#include "AirTransport.h"
#include "RoadTransport.h"
#include "RailTransport.h"
#include "SeaTransport.h"
#include "RiverTransport.h"
#include "FormatUtils.h"

namespace {

    /**
     * @brief Пункты главного меню программы.
     */
    enum class MainMenuChoice {
        Exit = 0,                       ///< "0 - Выход"
        ShowRoutesAndPrices = 1,        ///< "1 - Список маршрутов и цены на них (Задание 1)"
        ShowTransportOnRoute = 2,       ///< "2 - Список транспорта на маршруте (Задание 2)"
        ShowTravelVariants = 3,         ///< "3 - Варианты проезда по маршруту (Задание 3)"
        CalculateShippingCost = 4,      ///< "4 - Расчет стоимости перевозки со скидкой (Задание 4)"
        ShowCargoTurnover = 5,          ///< "5 - Грузооборот по маршруту (Задание 5)"
        ShowAllVehiclesPolymorphic = 6  ///< "6 - Полиморфный обход коллекции ТС (Задание 1 общее)"
    };

    /**
     * @brief Выбор вида транспорта при расчете стоимости (меню).
     */
    enum class TransportTypeChoice {
        Air = 1,    ///< "1 - Воздушный"
        Road = 2,   ///< "2 - Автомобильный"
        Rail = 3,   ///< "3 - Железнодорожный"
        Sea = 4,    ///< "4 - Морской"
        River = 5   ///< "5 - Речной"
    };

    /**
     * @brief Выбор бинарного ответа да/нет.
     */
    enum class RegularClientChoice {
        No = 0,
        Yes = 1
    };

#ifdef _WIN32
    /**
     * @brief Переключает кодовые страницы ввода/вывода консоли Windows в UTF-8.
     */
    void EnableUtf8Console();
#endif

    /** @brief Печатает горизонтальную разделительную линию в std::cout. */
    void PrintDivider();

    /**
     * @brief Формирует демонстрационную транспортную компанию: регистрирует маршруты,
     *        весь авто/авиа/ж-д/морской парк, базу клиентов и журнал выполненных рейсов.
     * @return Экземпляр TransportCompany, готовый к демонстрации.
     */
    TransportCompany CreateDemoCompany();

    /**
     * @brief Выводит информацию о транспортном средстве через ссылку на базовый класс Transport.
     * @param index   Порядковый номер транспортного средства.
     * @param vehicle Ссылка на транспортное средство.
     */
    void PrintVehicleInfo(const size_t index, const Transport& vehicle);

    /**
     * @brief Выводит весь парк транспортных средств компании через полиморфный вызов
     *        метода базового класса Transport::GetInfo().
     * @param company Транспортная компания.
     */
    void PrintFleetPolymorphically(const TransportCompany& company);

    /**
     * @brief Выводит перечень маршрутов компании с расстояниями, базовыми тарифами
     *        и доступными видами сообщения.
     * @param company Транспортная компания.
     */
    void ShowRoutesAndPrices(const TransportCompany& company);

    /**
     * @brief Запрашивает у пользователя название маршрута и выводит весь транспорт,
     *        закрепленный за данным маршрутом.
     * @param company Транспортная компания.
     */
    void ShowTransportOnRoute(const TransportCompany& company);

    /**
     * @brief Запрашивает название маршрута и выводит допустимые варианты проезда
     *        (виды транспорта: воздушный, речной, морской, железнодорожный, авто).
     * @param company Транспортная компания.
     */
    void ShowTravelVariants(const TransportCompany& company);

    /**
     * @brief Запрашивает параметры перевозки (маршрут, вид транспорта, вес груза,
     *        статус клиента) и выводит подробный расчет с учетом персональной скидки.
     * @param company Транспортная компания.
     */
    void CalculateShippingCost(const TransportCompany& company);

    /**
     * @brief Запрашивает название маршрута и выводит статистику грузооборота:
     *        количество рейсов, суммарный тоннаж, грузооборот в т·км и общую выручку.
     * @param company Транспортная компания.
     */
    void ShowCargoTurnover(const TransportCompany& company);

    /** @brief Печатает пункты главного меню. */
    void PrintMenu();

}

/**
 * @brief Точка входа программы. Демонстрирует полиморфный вывод парка
 *        транспортных средств и интерактивное меню для вариантов заданий 1-5.
 * @return 0, если программа выполнена корректно.
 */
int main() {
#ifdef _WIN32
    EnableUtf8Console();
#endif

    const TransportCompany company = CreateDemoCompany();

    std::cout << "============================================================\n";
    std::cout << "  " << company.GetName() << "\n";
    std::cout << "  Демонстрационная программа (Вариант 15)\n";
    std::cout << "============================================================\n\n";

    PrintFleetPolymorphically(company);

    bool running = true;
    while (running) {
        PrintMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            break;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (static_cast<MainMenuChoice>(choice)) {
        case MainMenuChoice::ShowRoutesAndPrices:
            ShowRoutesAndPrices(company);
            break;
        case MainMenuChoice::ShowTransportOnRoute:
            ShowTransportOnRoute(company);
            break;
        case MainMenuChoice::ShowTravelVariants:
            ShowTravelVariants(company);
            break;
        case MainMenuChoice::CalculateShippingCost:
            CalculateShippingCost(company);
            break;
        case MainMenuChoice::ShowCargoTurnover:
            ShowCargoTurnover(company);
            break;
        case MainMenuChoice::ShowAllVehiclesPolymorphic:
            PrintFleetPolymorphically(company);
            break;
        case MainMenuChoice::Exit:
            running = false;
            break;
        default:
            std::cout << "Неизвестный пункт меню. Повторите ввод.\n";
            break;
        }
    }

    std::cout << "\nРабота программы завершена.\n";
    return 0;
}

namespace {

#ifdef _WIN32
    void EnableUtf8Console() {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }
#endif

    void PrintDivider() {
        std::cout << "----------------------------------------------------------------------\n";
    }

    TransportCompany CreateDemoCompany() {
        TransportCompany company("Транспортно-логистическая компания \"Магистраль-Карго\"");

        company.AddTransport(AirTransport(
            "Ил-76ТД-90ВД", "RA-76950", 48.0, 780.0, 320.0, 12000, 4200, "Москва - Владивосток"));
        company.AddTransport(AirTransport(
            "Ан-124-100 Руслан", "RA-82079", 120.0, 800.0, 750.0, 11500, 4800, "Москва - Санкт-Петербург"));
        company.AddTransport(RoadTransport(
            "КамАЗ-5490 Neo", "А101ВЕ77", 20.0, 80.0, 65.0, "Тент-штора (еврофура)", 5, "Москва - Санкт-Петербург"));
        company.AddTransport(RoadTransport(
            "Scania R500", "В202СР78", 22.0, 85.0, 75.0, "Рефрижератор (-20...+12 C)", 5, "Москва - Нижний Новгород"));
        company.AddTransport(RailTransport(
            "2ЭС6 Синара (грузовой состав)", "2ЭС6-114", 3500.0, 70.0, 280.0, "Магистральный электровоз", 55, "Москва - Екатеринбург"));
        company.AddTransport(RailTransport(
            "2ТЭ25КМ Пересвет", "2ТЭ25КМ-0340", 4200.0, 65.0, 310.0, "Магистральный тепловоз", 65, "Москва - Владивосток"));
        company.AddTransport(SeaTransport(
            "Контейнеровоз Atlantic Carrier", "IMO 9458214", 18500.0, 38.0, 420.0, "Контейнеровоз ячеистого типа", 11.5, "Санкт-Петербург - Калининград"));
        company.AddTransport(SeaTransport(
            "Сухогруз Восток-Лидер", "IMO 9123880", 12000.0, 32.0, 350.0, "Универсальный сухогруз", 8.2, "Владивосток - Шанхай"));
        company.AddTransport(RiverTransport(
            "Сухогруз Волго-Дон 5050", "Р-08-112", 5000.0, 22.0, 95.0, "Волго-Балтийский водный путь", true, "Нижний Новгород - Астрахань"));
        company.AddTransport(RiverTransport(
            "Барже-буксирный состав Ока-Рейс", "Р-14-885", 3800.0, 18.0, 80.0, "Волжский бассейн", false, "Нижний Новгород - Астрахань"));
        company.AddTransport(RoadTransport(
            "МАЗ-6430", "Е303ХМ77", 24.0, 75.0, 70.0, "Низкорамный тяжеловозный трал", 6, ""));

        company.AddRoute(Route(
            "Москва - Санкт-Петербург",
            "Москва", "Санкт-Петербург", 700.0, 15000.0,
            { TransportType::Road, TransportType::Rail, TransportType::Air }));

        company.AddRoute(Route(
            "Москва - Екатеринбург",
            "Москва", "Екатеринбург", 1800.0, 32000.0,
            { TransportType::Rail, TransportType::Road, TransportType::Air }));

        company.AddRoute(Route(
            "Москва - Владивосток",
            "Москва", "Владивосток", 9100.0, 95000.0,
            { TransportType::Rail, TransportType::Air }));

        company.AddRoute(Route(
            "Санкт-Петербург - Калининград",
            "Санкт-Петербург", "Калининград", 1050.0, 28000.0,
            { TransportType::Sea, TransportType::Air }));

        company.AddRoute(Route(
            "Нижний Новгород - Астрахань",
            "Нижний Новгород", "Астрахань", 1950.0, 22000.0,
            { TransportType::River, TransportType::Rail, TransportType::Road }));

        company.AddRoute(Route(
            "Владивосток - Шанхай",
            "Владивосток", "Шанхай", 1800.0, 45000.0,
            { TransportType::Sea, TransportType::Air }));

        company.RegisterClient(Client("ПАО \"Северсталь\"", "+7 (8202) 53-09-00", true, 15.0));
        company.RegisterClient(Client("ООО \"АгроТрейд\"", "+7 (495) 777-12-34", true, 10.0));
        company.RegisterClient(Client("ИП Иванов А.С.", "+7 (916) 111-22-33", false, 0.0));
        company.RegisterClient(Client("АО \"ТехноИмпорт\"", "+7 (812) 333-44-55", true, 12.0));

        company.RegisterShipment(Shipment(
            "MS-101", "ООО \"АгроТрейд\"", "Москва - Санкт-Петербург", 700.0,
            Cargo("Продукты питания замороженные", 18.0, 75.0, false),
            TransportType::Road, "КамАЗ-5490 Neo",
            Date(2026, 9, 10), 58500.0, 6500.0));

        company.RegisterShipment(Shipment(
            "MS-102", "АО \"ТехноИмпорт\"", "Москва - Санкт-Петербург", 700.0,
            Cargo("Серверное телекоммуникационное оборудование", 5.0, 20.0, true),
            TransportType::Air, "Ан-124-100 Руслан",
            Date(2026, 9, 15), 475200.0, 64800.0));

        company.RegisterShipment(Shipment(
            "MS-103", "ИП Иванов А.С.", "Москва - Санкт-Петербург", 700.0,
            Cargo("Строительные отделочные смеси", 20.0, 50.0, false),
            TransportType::Road, "КамАЗ-5490 Neo",
            Date(2026, 9, 20), 65000.0, 0.0));

        company.RegisterShipment(Shipment(
            "NA-201", "ПАО \"Северсталь\"", "Нижний Новгород - Астрахань", 1950.0,
            Cargo("Прокат листовой черных металлов", 4200.0, 1200.0, false),
            TransportType::River, "Сухогруз Волго-Дон 5050",
            Date(2026, 8, 12), 191250.0, 33750.0));

        company.RegisterShipment(Shipment(
            "NA-202", "ООО \"АгроТрейд\"", "Нижний Новгород - Астрахань", 1950.0,
            Cargo("Зерно пшеницы фуражной", 3500.0, 2800.0, false),
            TransportType::River, "Барже-буксирный состав Ока-Рейс",
            Date(2026, 9, 5), 159300.0, 17700.0));

        company.RegisterShipment(Shipment(
            "SK-301", "АО \"ТехноИмпорт\"", "Санкт-Петербург - Калининград", 1050.0,
            Cargo("Партия 40-футовых морских контейнеров", 12500.0, 18000.0, false),
            TransportType::Sea, "Контейнеровоз Atlantic Carrier",
            Date(2026, 9, 18), 412720.0, 56280.0));

        return company;
    }

    void PrintVehicleInfo(const size_t index, const Transport& vehicle) {
        std::cout << index << ". " << vehicle.GetInfo() << "\n";
    }

    void PrintFleetPolymorphically(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 1 (общее). Полиморфный вывод парка транспортных средств:\n";
        PrintDivider();
        size_t index = 1;
        for (const AirTransport& v : company.GetAirVehicles())     { PrintVehicleInfo(index++, v); }
        for (const RoadTransport& v : company.GetRoadVehicles())   { PrintVehicleInfo(index++, v); }
        for (const RailTransport& v : company.GetRailVehicles())   { PrintVehicleInfo(index++, v); }
        for (const SeaTransport& v : company.GetSeaVehicles())     { PrintVehicleInfo(index++, v); }
        for (const RiverTransport& v : company.GetRiverVehicles()) { PrintVehicleInfo(index++, v); }
        std::cout << "\nВсего транспортных средств в парке: " << (index - 1) << "\n";
    }

    void ShowRoutesAndPrices(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 1. Список маршрутов, обслуживаемых компанией и цены на них:\n";
        PrintDivider();

        const std::vector<Route>& routes = company.GetRoutes();
        for (size_t i = 0; i < routes.size(); ++i) {
            std::cout << (i + 1) << ". " << routes[i].GetInfo() << "\n";
        }
    }

    void ShowTransportOnRoute(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 2. Список транспорта, занятого на данном маршруте.\n";
        std::cout << "Введите название маршрута (например: Москва - Санкт-Петербург): ";
        std::string routeName;
        std::getline(std::cin, routeName);

        std::vector<AirTransport> airVehicles;
        std::vector<RoadTransport> roadVehicles;
        std::vector<RailTransport> railVehicles;
        std::vector<SeaTransport> seaVehicles;
        std::vector<RiverTransport> riverVehicles;

        company.GetVehiclesOnRoute(routeName, airVehicles);
        company.GetVehiclesOnRoute(routeName, roadVehicles);
        company.GetVehiclesOnRoute(routeName, railVehicles);
        company.GetVehiclesOnRoute(routeName, seaVehicles);
        company.GetVehiclesOnRoute(routeName, riverVehicles);

        const size_t totalCount = airVehicles.size() + roadVehicles.size() +
                                  railVehicles.size() + seaVehicles.size() + riverVehicles.size();

        PrintDivider();
        if (totalCount == 0) {
            std::cout << "На маршруте \"" << routeName << "\" сейчас нет закрепленного транспорта\n"
                      << "(или маршрут не найден в реестре компании).\n";
        } else {
            std::cout << "Транспорт, закрепленный за маршрутом \"" << routeName << "\":\n";
            size_t index = 1;
            for (const AirTransport& v : airVehicles)     { std::cout << "  " << index++ << ") " << v.GetInfo() << "\n"; }
            for (const RoadTransport& v : roadVehicles)   { std::cout << "  " << index++ << ") " << v.GetInfo() << "\n"; }
            for (const RailTransport& v : railVehicles)   { std::cout << "  " << index++ << ") " << v.GetInfo() << "\n"; }
            for (const SeaTransport& v : seaVehicles)     { std::cout << "  " << index++ << ") " << v.GetInfo() << "\n"; }
            for (const RiverTransport& v : riverVehicles) { std::cout << "  " << index++ << ") " << v.GetInfo() << "\n"; }
        }
    }

    void ShowTravelVariants(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 3. Список вариантов проезда / видов доставки по маршруту.\n";
        std::cout << "Введите название маршрута (например: Санкт-Петербург - Калининград): ";
        std::string routeName;
        std::getline(std::cin, routeName);

        Route route;
        PrintDivider();
        if (!company.FindRoute(routeName, route)) {
            std::cout << "Маршрут \"" << routeName << "\" не найден в реестре компании.\n";
        } else {
            std::cout << "Маршрут: \"" << route.GetName() << "\"\n";
            std::cout << "Пункт отправления: " << route.GetOrigin() << "\n";
            std::cout << "Пункт назначения:  " << route.GetDestination() << "\n";
            std::cout << "Протяженность:     " << FormatUtils::FormatDecimal(route.GetDistanceKm(), 0) << " км\n";
            std::cout << "Базовый тариф:     " << FormatUtils::FormatMoney(route.GetBasePrice()) << " руб.\n";
            std::cout << "Доступные варианты сообщения:\n";
            const std::vector<TransportType>& variants = route.GetSupportedTransportTypes();
            for (size_t i = 0; i < variants.size(); ++i) {
                std::cout << "  " << (i + 1) << ") " << TransportTypeHelper::ToString(variants[i]) << "\n";
            }
        }
    }

    void CalculateShippingCost(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 4. Расчет стоимости услуг по перевозке груза (со скидкой клиентам).\n";
        std::cout << "Введите название маршрута: ";
        std::string routeName;
        std::getline(std::cin, routeName);

        Route foundRoute;
        if (!company.FindRoute(routeName, foundRoute)) {
            std::cout << "Маршрут \"" << routeName << "\" не найден.\n";
            return;
        }

        std::cout << "Выберите вид транспорта:\n"
                  << "  " << static_cast<int>(TransportTypeChoice::Air) << " - Воздушный (самолет)\n"
                  << "  " << static_cast<int>(TransportTypeChoice::Road) << " - Автомобильный (грузовик)\n"
                  << "  " << static_cast<int>(TransportTypeChoice::Rail) << " - Железнодорожный (поезд)\n"
                  << "  " << static_cast<int>(TransportTypeChoice::Sea) << " - Морской (морское судно)\n"
                  << "  " << static_cast<int>(TransportTypeChoice::River) << " - Речной (речное судно/баржа)\n"
                  << "Ваш выбор: ";
        int typeChoice = static_cast<int>(TransportTypeChoice::Road);
        std::cin >> typeChoice;

        TransportType transportType = TransportType::Road;
        switch (static_cast<TransportTypeChoice>(typeChoice)) {
        case TransportTypeChoice::Air:
            transportType = TransportType::Air;
            break;
        case TransportTypeChoice::Road:
            transportType = TransportType::Road;
            break;
        case TransportTypeChoice::Rail:
            transportType = TransportType::Rail;
            break;
        case TransportTypeChoice::Sea:
            transportType = TransportType::Sea;
            break;
        case TransportTypeChoice::River:
            transportType = TransportType::River;
            break;
        default:
            std::cout << "Некорректный выбор, применен автомобильный транспорт.\n";
            transportType = TransportType::Road;
            break;
        }

        std::cout << "Введите массу груза (в тоннах): ";
        double weight = 1.0;
        std::cin >> weight;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Введите имя клиента (или нажмите Enter для анонимного расчета): ";
        std::string clientName;
        std::getline(std::cin, clientName);

        CostCalculationResult result;
        if (!clientName.empty()) {
            result = company.CalculateShippingCost(routeName, transportType, weight, clientName);
            Client client;
            if (company.FindClient(clientName, client)) {
                std::cout << "\nНайдена учетная запись клиента: " << client.GetInfo() << "\n";
            } else {
                std::cout << "\nКлиент \"" << clientName << "\" не найден в базе, расчет по базовой ставке.\n";
            }
        } else {
            std::cout << "Клиент является постоянным? ("
                      << static_cast<int>(RegularClientChoice::Yes) << " - да, "
                      << static_cast<int>(RegularClientChoice::No) << " - нет): ";
            int reg = static_cast<int>(RegularClientChoice::No);
            std::cin >> reg;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            const bool isReg = (static_cast<RegularClientChoice>(reg) == RegularClientChoice::Yes);
            result = company.CalculateShippingCostWithDiscount(routeName, transportType, weight, isReg, 10.0);
        }

        PrintDivider();
        std::cout << "Результат расчета стоимости перевозки:\n";
        std::cout << result.explanation << "\n";
    }

    void ShowCargoTurnover(const TransportCompany& company) {
        PrintDivider();
        std::cout << "Задание 5. Грузооборот по данному маршруту.\n";
        std::cout << "Введите название маршрута (например: Москва - Санкт-Петербург): ";
        std::string routeName;
        std::getline(std::cin, routeName);

        Route route;
        if (!company.FindRoute(routeName, route)) {
            std::cout << "Маршрут \"" << routeName << "\" не найден в реестре компании.\n";
            return;
        }

        const RouteTurnoverSummary summary = company.GetCargoTurnoverForRoute(routeName);
        PrintDivider();
        std::cout << summary.GetSummaryInfo() << "\n\n";

        if (!summary.shipments.empty()) {
            std::cout << "Список выполненных рейсов по маршруту:\n";
            for (size_t i = 0; i < summary.shipments.size(); ++i) {
                std::cout << "  " << (i + 1) << ". " << summary.shipments[i].GetInfo() << "\n";
            }
        } else {
            std::cout << "По данному маршруту еще не зарегистрировано выполненных рейсов.\n";
        }
    }

    void PrintMenu() {
        PrintDivider();
        std::cout << "ГЛАВНОЕ МЕНЮ:\n";
        std::cout << static_cast<int>(MainMenuChoice::ShowRoutesAndPrices)
                  << " - Список маршрутов и цены на них (Задание 1)\n";
        std::cout << static_cast<int>(MainMenuChoice::ShowTransportOnRoute)
                  << " - Список транспорта на данном маршруте (Задание 2)\n";
        std::cout << static_cast<int>(MainMenuChoice::ShowTravelVariants)
                  << " - Варианты проезда по маршруту (Задание 3)\n";
        std::cout << static_cast<int>(MainMenuChoice::CalculateShippingCost)
                  << " - Расчет стоимости перевозки со скидкой (Задание 4)\n";
        std::cout << static_cast<int>(MainMenuChoice::ShowCargoTurnover)
                  << " - Грузооборот по маршруту (Задание 5)\n";
        std::cout << static_cast<int>(MainMenuChoice::ShowAllVehiclesPolymorphic)
                  << " - Полиморфный список парка ТС (Задание 1 общее)\n";
        std::cout << static_cast<int>(MainMenuChoice::Exit)
                  << " - Выход\n";
        std::cout << "Ваш выбор: ";
    }

}
