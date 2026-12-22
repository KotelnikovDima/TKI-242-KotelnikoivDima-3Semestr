#include "CppUnitTest.h"
#include "Date.h"
#include "FormatUtils.h"
#include "Transport.h"
#include "AirTransport.h"
#include "RoadTransport.h"
#include "RailTransport.h"
#include "SeaTransport.h"
#include "RiverTransport.h"
#include "Route.h"
#include "Cargo.h"
#include "Client.h"
#include "Shipment.h"
#include "TransportCompany.h"
#include <stdexcept>
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TransportCompanyTests
{
    TEST_CLASS(DateTests)
    {
    public:
        TEST_METHOD(Parse_ValidIsoString_ReturnsCorrectComponents)
        {
            Date d = Date::Parse("2026-09-28");
            Assert::AreEqual(2026, d.GetYear());
            Assert::AreEqual(9, d.GetMonth());
            Assert::AreEqual(28, d.GetDay());
        }

        TEST_METHOD(Parse_InvalidFormat_ThrowsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Date::Parse("28.09.2026");
            });
        }

        TEST_METHOD(Parse_InvalidDay_ThrowsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Date::Parse("2026-02-30");
            });
        }

        TEST_METHOD(Constructor_InvalidMonth_ThrowsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Date invalid(2026, 13, 10);
                (void)invalid;
            });
        }

        TEST_METHOD(Constructor_InvalidDay_ThrowsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Date invalid(2026, 2, 29);
                (void)invalid;
            });
        }

        TEST_METHOD(LeapYear_February29_IsValid)
        {
            Date d(2028, 2, 29);
            Assert::AreEqual(29, d.GetDay());
            Assert::IsTrue(Date::IsLeapYear(2028));
            Assert::IsFalse(Date::IsLeapYear(2026));
        }

        TEST_METHOD(LeapYear_CenturyRule_1900IsNotLeap_2000IsLeap)
        {
            Assert::IsFalse(Date::IsLeapYear(1900));
            Assert::IsTrue(Date::IsLeapYear(2000));
            Assert::IsFalse(Date::IsLeapYear(2100));
        }

        TEST_METHOD(DaysUntil_CalculatesExactDifference)
        {
            Date start(2026, 9, 20);
            Date end(2026, 9, 27);
            Assert::AreEqual(7L, start.DaysUntil(end));
        }

        TEST_METHOD(DaysUntil_ReverseDates_ReturnsNegative)
        {
            Date start(2026, 9, 27);
            Date end(2026, 9, 20);
            Assert::AreEqual(-7L, start.DaysUntil(end));
        }

        TEST_METHOD(ComparisonOperators_WorkCorrectly)
        {
            Date d1(2026, 1, 15);
            Date d2(2026, 5, 20);
            Assert::IsTrue(d1 < d2);
            Assert::IsTrue(d2 > d1);
            Assert::IsTrue(d1 != d2);
            Assert::IsTrue(d1 == Date(2026, 1, 15));
        }

        TEST_METHOD(ComparisonOperators_LessEqualAndGreaterEqual)
        {
            Date d1(2026, 6, 10);
            Date d2(2026, 6, 10);
            Date d3(2026, 6, 11);
            Assert::IsTrue(d1 <= d2);
            Assert::IsTrue(d1 >= d2);
            Assert::IsTrue(d1 <= d3);
            Assert::IsTrue(d3 >= d1);
        }

        TEST_METHOD(ToString_FormatsWithLeadingZeros)
        {
            Date d(2026, 4, 9);
            Assert::AreEqual(std::string("2026-04-09"), d.ToString());
        }
    };

    TEST_CLASS(FormatUtilsTests)
    {
    public:
        TEST_METHOD(FormatMoney_FormatsExactTwoDecimals)
        {
            Assert::AreEqual(std::string("1250.50"), FormatUtils::FormatMoney(1250.5));
            Assert::AreEqual(std::string("0.00"), FormatUtils::FormatMoney(0.0));
        }

        TEST_METHOD(FormatMoney_ZeroAndLargeAmounts)
        {
            Assert::AreEqual(std::string("1000000.00"), FormatUtils::FormatMoney(1000000.0));
            Assert::AreEqual(std::string("99.99"), FormatUtils::FormatMoney(99.99));
        }

        TEST_METHOD(FormatDecimal_CustomPrecision)
        {
            Assert::AreEqual(std::string("15.556"), FormatUtils::FormatDecimal(15.5556, 3));
            Assert::AreEqual(std::string("10.0"), FormatUtils::FormatDecimal(10.0, 1));
        }

        TEST_METHOD(FormatDecimal_ZeroPrecision)
        {
            Assert::AreEqual(std::string("700"), FormatUtils::FormatDecimal(700.0, 0));
            Assert::AreEqual(std::string("1050"), FormatUtils::FormatDecimal(1050.4, 0));
        }

        TEST_METHOD(EqualsIgnoreCase_AsciiStrings_CaseInsensitive)
        {
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("Hello", "hello"));
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("MOSCOW", "moscow"));
            Assert::IsFalse(FormatUtils::EqualsIgnoreCase("Moscow", "Minsk"));
        }

        TEST_METHOD(EqualsIgnoreCase_CyrillicStrings_CaseInsensitive)
        {
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("Москва", "москва"));
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("САНКТ-ПЕТЕРБУРГ", "санкт-петербург"));
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("Волго-Дон", "волго-дон"));
            Assert::IsFalse(FormatUtils::EqualsIgnoreCase("Москва", "Владивосток"));
        }

        TEST_METHOD(EqualsIgnoreCase_MixedCyrillicAndAscii)
        {
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("КамАЗ-5490 Neo", "камаз-5490 neo"));
            Assert::IsTrue(FormatUtils::EqualsIgnoreCase("IMO 9458214", "imo 9458214"));
            Assert::IsFalse(FormatUtils::EqualsIgnoreCase("Scania R500", "Scania R600"));
        }

        TEST_METHOD(ToLower_CyrillicAndAscii_ConvertsProperly)
        {
            Assert::AreEqual(std::string("москва"), FormatUtils::ToLower("МОСКВА"));
            Assert::AreEqual(std::string("hello мир"), FormatUtils::ToLower("HELLO МИР"));
        }
    };

    TEST_CLASS(TransportHierarchyTests)
    {
    public:
        TEST_METHOD(AirTransport_ReturnsCorrectTypeAndSpecifics)
        {
            AirTransport air("Ил-76ТД-90ВД", "RA-76950", 48.0, 780.0, 320.0, 12000, 4200, "Москва - Владивосток");
            Assert::IsTrue(TransportType::Air == air.GetType());
            Assert::AreEqual(std::string("Воздушный (самолет)"), air.GetTypeName());
            Assert::AreEqual(12000, air.GetMaxAltitudeMeters());
            Assert::AreEqual(4200, air.GetFlightRangeKm());
            Assert::IsTrue(air.IsAssignedToRoute("Москва - Владивосток"));
        }

        TEST_METHOD(AirTransport_GettersAndSetters_MaxAltitudeAndRange)
        {
            AirTransport air("Ан-124", "RA-82079", 120.0, 800.0, 750.0, 11500, 4800, "");
            air.SetMaxAltitudeMeters(12500);
            air.SetFlightRangeKm(5000);
            Assert::AreEqual(12500, air.GetMaxAltitudeMeters());
            Assert::AreEqual(5000, air.GetFlightRangeKm());
        }

        TEST_METHOD(AirTransport_CalculateDeliveryTime)
        {
            AirTransport air("Ил-76", "RA-76950", 48.0, 780.0, 320.0, 12000, 4200, "");
            Assert::AreEqual(2.0, air.CalculateDeliveryTimeHours(1560.0), 0.01);
        }

        TEST_METHOD(AirTransport_CalculateTripCost)
        {
            AirTransport air("Ил-76", "RA-76950", 48.0, 780.0, 320.0, 12000, 4200, "");
            Assert::AreEqual(320000.0, air.CalculateTripCost(1000.0), 0.01);
        }

        TEST_METHOD(RoadTransport_ReturnsCorrectTypeAndSpecifics)
        {
            RoadTransport road("КамАЗ-5490 Neo", "А101ВЕ77", 20.0, 80.0, 65.0, "Тент", 5, "Москва - Санкт-Петербург");
            Assert::IsTrue(TransportType::Road == road.GetType());
            Assert::AreEqual(std::string("Тент"), road.GetTrailerType());
            Assert::AreEqual(5, road.GetAxleCount());
            Assert::IsTrue(road.IsAssignedToRoute("москва - санкт-петербург"));
        }

        TEST_METHOD(RoadTransport_GettersAndSetters_TrailerTypeAndAxles)
        {
            RoadTransport road("Scania", "В202СР78", 22.0, 85.0, 75.0, "Тент", 5, "");
            road.SetTrailerType("Рефрижератор");
            road.SetAxleCount(6);
            Assert::AreEqual(std::string("Рефрижератор"), road.GetTrailerType());
            Assert::AreEqual(6, road.GetAxleCount());
        }

        TEST_METHOD(RoadTransport_CalculateTripCost)
        {
            RoadTransport road("КамАЗ-5490 Neo", "А101ВЕ77", 20.0, 80.0, 65.0, "Тент", 5, "");
            Assert::AreEqual(45500.0, road.CalculateTripCost(700.0), 0.01);
        }

        TEST_METHOD(RailTransport_ReturnsCorrectTypeAndSpecifics)
        {
            RailTransport rail("2ЭС6 Синара", "2ЭС6-114", 3500.0, 70.0, 280.0, "Электровоз", 55, "Москва - Екатеринбург");
            Assert::IsTrue(TransportType::Rail == rail.GetType());
            Assert::AreEqual(std::string("Электровоз"), rail.GetLocomotiveType());
            Assert::AreEqual(55, rail.GetCarriageCount());
        }

        TEST_METHOD(RailTransport_GettersAndSetters_LocomotiveTypeAndCars)
        {
            RailTransport rail("2ТЭ25КМ", "0340", 4200.0, 65.0, 310.0, "Тепловоз", 60, "");
            rail.SetLocomotiveType("Магистральный тепловоз");
            rail.SetCarriageCount(65);
            Assert::AreEqual(std::string("Магистральный тепловоз"), rail.GetLocomotiveType());
            Assert::AreEqual(65, rail.GetCarriageCount());
        }

        TEST_METHOD(RailTransport_DeliveryTimeCalculation)
        {
            RailTransport rail("2ЭС6", "2ЭС6-114", 3500.0, 70.0, 280.0, "Электровоз", 55, "");
            Assert::AreEqual(20.0, rail.CalculateDeliveryTimeHours(1400.0), 0.01);
        }

        TEST_METHOD(SeaTransport_ReturnsCorrectTypeAndSpecifics)
        {
            SeaTransport sea("Atlantic Carrier", "IMO 9458214", 18500.0, 38.0, 420.0, "Контейнеровоз", 11.5, "Санкт-Петербург - Калининград");
            Assert::IsTrue(TransportType::Sea == sea.GetType());
            Assert::AreEqual(std::string("Контейнеровоз"), sea.GetVesselType());
            Assert::AreEqual(11.5, sea.GetMaxDraftMeters(), 0.001);
        }

        TEST_METHOD(SeaTransport_GettersAndSetters_VesselTypeAndDraft)
        {
            SeaTransport sea("Восток-Лидер", "IMO 9123880", 12000.0, 32.0, 350.0, "Сухогруз", 8.0, "");
            sea.SetVesselType("Универсальный сухогруз");
            sea.SetMaxDraftMeters(8.5);
            Assert::AreEqual(std::string("Универсальный сухогруз"), sea.GetVesselType());
            Assert::AreEqual(8.5, sea.GetMaxDraftMeters(), 0.001);
        }

        TEST_METHOD(RiverTransport_ReturnsCorrectTypeAndSpecifics)
        {
            RiverTransport river("Волго-Дон 5050", "Р-08-112", 5000.0, 22.0, 95.0, "Волго-Балтийский", true, "Нижний Новгород - Астрахань");
            Assert::IsTrue(TransportType::River == river.GetType());
            Assert::AreEqual(std::string("Волго-Балтийский"), river.GetBasinType());
            Assert::IsTrue(river.IsSelfPropelled());
        }

        TEST_METHOD(RiverTransport_GettersAndSetters_BasinAndSelfPropelled)
        {
            RiverTransport river("Ока-Рейс", "Р-14-885", 3800.0, 18.0, 80.0, "Волжский", false, "");
            river.SetBasinType("Волжский бассейн");
            river.SetSelfPropelled(true);
            Assert::AreEqual(std::string("Волжский бассейн"), river.GetBasinType());
            Assert::IsTrue(river.IsSelfPropelled());
        }

        TEST_METHOD(PolymorphicCallThroughBasePointer_IncludesModelAndSpecificDetails)
        {
            AirTransport air(
                "Ан-124-100 Руслан", "RA-82079", 120.0, 800.0, 750.0, 11500, 4800, "Москва - Санкт-Петербург");
            const Transport& t = air;

            std::string info = t.GetInfo();
            Assert::IsTrue(info.find("Ан-124-100") != std::string::npos);
            Assert::IsTrue(info.find("Воздушный (самолет)") != std::string::npos);
            Assert::IsTrue(info.find("120.0 т") != std::string::npos);
            Assert::IsTrue(info.find("макс. высота: 11500 м") != std::string::npos);
        }

        TEST_METHOD(RouteAssignment_AssignAndUnassignWorks)
        {
            RoadTransport road("Scania", "В202СР78", 22.0, 85.0, 75.0, "Рефрижератор", 5, "");
            Assert::IsTrue(road.IsInReserve());
            Assert::IsFalse(road.IsAssignedToRoute("Маршрут 1"));

            road.AssignRoute("Маршрут 1");
            Assert::IsFalse(road.IsInReserve());
            Assert::IsTrue(road.IsAssignedToRoute("Маршрут 1"));

            road.UnassignRoute();
            Assert::IsTrue(road.IsInReserve());
        }

        TEST_METHOD(RouteAssignment_CaseInsensitiveRouteCheck)
        {
            RoadTransport road("Scania", "В202СР78", 22.0, 85.0, 75.0, "Рефрижератор", 5, "МОСКВА - ТВЕРЬ");
            Assert::IsTrue(road.IsAssignedToRoute("москва - тверь"));
            Assert::IsTrue(road.IsAssignedToRoute("Москва - Тверь"));
            Assert::IsFalse(road.IsAssignedToRoute("Москва - Клин"));
        }

        TEST_METHOD(Transport_ReserveVehicle_ReturnsTrueForIsInReserve)
        {
            RoadTransport road("МАЗ-6430", "Е303ХМ77", 24.0, 75.0, 70.0, "Трал", 6, "");
            Assert::IsTrue(road.IsInReserve());
            Assert::AreEqual(std::string("В резерве"), road.GetAssignedRoute().empty() ? std::string("В резерве") : road.GetAssignedRoute());
        }
    };

    TEST_CLASS(RouteAndCargoTests)
    {
    public:
        TEST_METHOD(Route_SupportsTypesCorrectly)
        {
            Route r("Москва - СПб", "Москва", "СПб", 700.0, 15000.0,
                    { TransportType::Road, TransportType::Rail, TransportType::Air });

            Assert::IsTrue(r.SupportsTransportType(TransportType::Road));
            Assert::IsTrue(r.SupportsTransportType(TransportType::Rail));
            Assert::IsTrue(r.SupportsTransportType(TransportType::Air));
            Assert::IsFalse(r.SupportsTransportType(TransportType::Sea));
            Assert::IsFalse(r.SupportsTransportType(TransportType::River));

            r.AddSupportedTransportType(TransportType::Sea);
            Assert::IsTrue(r.SupportsTransportType(TransportType::Sea));
        }

        TEST_METHOD(Route_AddAndRemoveSupportedTransportType)
        {
            Route r("Маршрут", "А", "Б", 500.0, 10000.0, { TransportType::Road });
            r.AddSupportedTransportType(TransportType::Rail);
            Assert::IsTrue(r.SupportsTransportType(TransportType::Rail));

            r.RemoveSupportedTransportType(TransportType::Road);
            Assert::IsFalse(r.SupportsTransportType(TransportType::Road));
            Assert::IsTrue(r.SupportsTransportType(TransportType::Rail));
        }

        TEST_METHOD(Route_Getters_OriginDestinationDistanceBasePrice)
        {
            Route r("СПб - МСК", "Санкт-Петербург", "Москва", 700.0, 18000.0, { TransportType::Rail });
            Assert::AreEqual(std::string("СПб - МСК"), r.GetName());
            Assert::AreEqual(std::string("Санкт-Петербург"), r.GetOrigin());
            Assert::AreEqual(std::string("Москва"), r.GetDestination());
            Assert::AreEqual(700.0, r.GetDistanceKm(), 0.001);
            Assert::AreEqual(18000.0, r.GetBasePrice(), 0.001);
        }

        TEST_METHOD(Route_GetInfo_ContainsAllKeyData)
        {
            Route r("Москва - СПб", "Москва", "СПб", 700.0, 15000.0, { TransportType::Road });
            std::string info = r.GetInfo();
            Assert::IsTrue(info.find("Москва - СПб") != std::string::npos);
            Assert::IsTrue(info.find("700") != std::string::npos);
            Assert::IsTrue(info.find("15000") != std::string::npos);
        }

        TEST_METHOD(Cargo_PropertiesAndFragileCheck)
        {
            Cargo c("Оборудование", 15.5, 30.0, true);
            Assert::AreEqual(std::string("Оборудование"), c.GetDescription());
            Assert::AreEqual(15.5, c.GetWeightTons(), 0.001);
            Assert::AreEqual(30.0, c.GetVolumeM3(), 0.001);
            Assert::IsTrue(c.IsFragile());
        }

        TEST_METHOD(Cargo_CalculateDensity_WeightDividedByVolume)
        {
            Cargo c("Песок", 20.0, 10.0, false);
            Assert::AreEqual(2.0, c.CalculateDensity(), 0.001);
        }

        TEST_METHOD(Cargo_ZeroVolume_DensityReturnsZero)
        {
            Cargo c("Негабарит", 10.0, 0.0, false);
            Assert::AreEqual(0.0, c.CalculateDensity(), 0.001);
        }

        TEST_METHOD(Client_RegularStatusAndDiscount)
        {
            Client c1("Иванов", "+79160000000", false, 0.0);
            Assert::IsFalse(c1.IsRegular());
            Assert::AreEqual(0.0, c1.GetDiscountPercent(), 0.001);

            c1.SetRegular(true, 15.0);
            Assert::IsTrue(c1.IsRegular());
            Assert::AreEqual(15.0, c1.GetDiscountPercent(), 0.001);
        }

        TEST_METHOD(Client_SetPhoneAndDiscount)
        {
            Client c("ООО Вектор", "+74950001122", true, 10.0);
            c.SetPhone("+74959998877");
            Assert::AreEqual(std::string("+74959998877"), c.GetPhone());
        }

        TEST_METHOD(Client_DiscountClamped_BetweenZeroAndHundred)
        {
            Client c("Тест", "+7000", true, 150.0);
            Assert::IsTrue(c.GetDiscountPercent() <= 100.0);

            Client cNeg("Тест", "+7000", true, -10.0);
            Assert::IsTrue(cNeg.GetDiscountPercent() >= 0.0);
        }

        TEST_METHOD(Shipment_CalculatesCargoTurnoverCorrectly)
        {
            Shipment s("S-1", "Клиент 1", "МСК-СПБ", 700.0,
                       Cargo("Груз 1", 20.0, 50.0, false),
                       TransportType::Road, "КамАЗ",
                       Date(2026, 9, 10), 60000.0, 5000.0);

            Assert::AreEqual(14000.0, s.GetCargoTurnoverTkm(), 0.001);
            Assert::AreEqual(60000.0, s.GetFinalCost(), 0.001);
            Assert::AreEqual(5000.0, s.GetDiscountApplied(), 0.001);
        }

        TEST_METHOD(Shipment_Getters_MatchConstructorArguments)
        {
            Shipment s("S-99", "ПАО Клиент", "Маршрут А-Б", 500.0,
                       Cargo("Уголь", 50.0, 40.0, false),
                       TransportType::Rail, "2ЭС6",
                       Date(2026, 8, 15), 120000.0, 10000.0);

            Assert::AreEqual(std::string("S-99"), s.GetShipmentId());
            Assert::AreEqual(std::string("ПАО Клиент"), s.GetClientName());
            Assert::AreEqual(std::string("Маршрут А-Б"), s.GetRouteName());
            Assert::AreEqual(500.0, s.GetDistanceKm(), 0.001);
            Assert::IsTrue(TransportType::Rail == s.GetTransportType());
            Assert::AreEqual(std::string("2ЭС6"), s.GetTransportModel());
            Assert::AreEqual(std::string("2026-08-15"), s.GetDate().ToString());
        }
    };

    TEST_CLASS(CompanyTasksTests)
    {
    private:
        static TransportCompany BuildSampleCompany()
        {
            TransportCompany company("Тестовая Транспортная Компания");

            company.AddRoute(Route(
                "Москва - Санкт-Петербург", "Москва", "Санкт-Петербург", 700.0, 15000.0,
                { TransportType::Road, TransportType::Rail, TransportType::Air }));

            company.AddRoute(Route(
                "Санкт-Петербург - Калининград", "Санкт-Петербург", "Калининград", 1050.0, 28000.0,
                { TransportType::Sea, TransportType::Air }));

            company.AddRoute(Route(
                "Нижний Новгород - Астрахань", "Нижний Новгород", "Астрахань", 1950.0, 22000.0,
                { TransportType::River, TransportType::Rail }));

            static RoadTransport v1(
                "КамАЗ-5490", "А101ВЕ77", 20.0, 80.0, 65.0, "Тент", 5, "Москва - Санкт-Петербург");

            static AirTransport v2(
                "Ил-76", "RA-76950", 48.0, 780.0, 320.0, 12000, 4200, "Москва - Санкт-Петербург");

            static SeaTransport v3(
                "Atlantic Carrier", "IMO 9458214", 18500.0, 38.0, 420.0, "Контейнеровоз", 11.5, "Санкт-Петербург - Калининград");

            static RiverTransport v4(
                "Волго-Дон 5050", "Р-08-112", 5000.0, 22.0, 95.0, "Волго-Балтийский", true, "Нижний Новгород - Астрахань");

            static RoadTransport v5(
                "МАЗ-6430", "Е303ХМ77", 24.0, 75.0, 70.0, "Трал", 6, "");

            company.AddTransport(v1);
            company.AddTransport(v2);
            company.AddTransport(v3);
            company.AddTransport(v4);
            company.AddTransport(v5);

            company.RegisterClient(Client("ПАО Северсталь", "+78202530900", true, 15.0));
            company.RegisterClient(Client("ИП Обычный", "+79161112233", false, 0.0));

            company.RegisterShipment(Shipment(
                "R-1", "ПАО Северсталь", "Москва - Санкт-Петербург", 700.0,
                Cargo("Сталь листовая", 20.0, 10.0, false),
                TransportType::Road, "КамАЗ-5490",
                Date(2026, 9, 1), 60000.0, 9000.0));

            company.RegisterShipment(Shipment(
                "R-2", "ИП Обычный", "Москва - Санкт-Петербург", 700.0,
                Cargo("Запчасти", 10.0, 15.0, false),
                TransportType::Road, "КамАЗ-5490",
                Date(2026, 9, 10), 55000.0, 0.0));

            return company;
        }

    public:
        TEST_METHOD(Task1_GetRoutes_ReturnsAllRegisteredRoutes)
        {
            TransportCompany company = BuildSampleCompany();
            const std::vector<Route>& routes = company.GetRoutes();
            Assert::AreEqual(static_cast<size_t>(3), routes.size());
            Assert::AreEqual(std::string("Москва - Санкт-Петербург"), routes[0].GetName());
            Assert::AreEqual(15000.0, routes[0].GetBasePrice(), 0.001);
        }

        TEST_METHOD(Task1_FindRoute_CaseInsensitiveSearch)
        {
            TransportCompany company = BuildSampleCompany();
            Route r;
            Assert::IsTrue(company.FindRoute("москва - санкт-петербург", r));
            Assert::AreEqual(700.0, r.GetDistanceKm(), 0.001);

            Route missing;
            Assert::IsFalse(company.FindRoute("Неизвестный маршрут", missing));
        }

        TEST_METHOD(Task1_AddDuplicateRoute_OverwritesExisting)
        {
            TransportCompany company = BuildSampleCompany();
            size_t initialCount = company.GetRoutes().size();

            company.AddRoute(Route("Москва - Санкт-Петербург", "Москва", "Санкт-Петербург", 705.0, 16000.0, { TransportType::Road }));
            Assert::AreEqual(initialCount, company.GetRoutes().size());

            Route updated;
            Assert::IsTrue(company.FindRoute("Москва - Санкт-Петербург", updated));
            Assert::AreEqual(16000.0, updated.GetBasePrice(), 0.001);
        }

        TEST_METHOD(Task2_GetVehiclesOnRoute_ReturnsOnlyAssignedVehicles)
        {
            TransportCompany company = BuildSampleCompany();
            std::vector<RoadTransport> roadVehicles;
            std::vector<AirTransport> airVehicles;
            company.GetVehiclesOnRoute("Москва - Санкт-Петербург", roadVehicles);
            company.GetVehiclesOnRoute("Москва - Санкт-Петербург", airVehicles);
            Assert::AreEqual(static_cast<size_t>(2), roadVehicles.size() + airVehicles.size());
        }

        TEST_METHOD(Task2_GetVehiclesOnRoute_EmptyForRouteWithoutVehicles)
        {
            TransportCompany company = BuildSampleCompany();
            std::vector<RoadTransport> roadVehicles;
            std::vector<AirTransport> airVehicles;
            company.GetVehiclesOnRoute("Маршрут без ТС", roadVehicles);
            company.GetVehiclesOnRoute("Маршрут без ТС", airVehicles);
            Assert::IsTrue(roadVehicles.empty() && airVehicles.empty());
        }

        TEST_METHOD(Task2_MultipleVehiclesDifferentTypesOnSameRoute)
        {
            TransportCompany company = BuildSampleCompany();
            std::vector<RoadTransport> roadVehicles;
            std::vector<AirTransport> airVehicles;
            company.GetVehiclesOnRoute("Москва - Санкт-Петербург", roadVehicles);
            company.GetVehiclesOnRoute("Москва - Санкт-Петербург", airVehicles);

            Assert::AreEqual(static_cast<size_t>(1), roadVehicles.size());
            Assert::AreEqual(static_cast<size_t>(1), airVehicles.size());
            Assert::IsTrue(roadVehicles[0].GetType() == TransportType::Road);
            Assert::IsTrue(airVehicles[0].GetType() == TransportType::Air);
        }

        TEST_METHOD(Task3_GetTravelVariants_ReturnsSupportedTypes)
        {
            TransportCompany company = BuildSampleCompany();
            const std::vector<TransportType> variants = company.GetTravelVariantsForRoute("Санкт-Петербург - Калининград");
            Assert::AreEqual(static_cast<size_t>(2), variants.size());
            Assert::IsTrue(variants[0] == TransportType::Sea || variants[1] == TransportType::Sea);
            Assert::IsTrue(variants[0] == TransportType::Air || variants[1] == TransportType::Air);
        }

        TEST_METHOD(Task3_GetTravelVariantsString_ContainsExpectedModes)
        {
            TransportCompany company = BuildSampleCompany();
            std::string s = company.GetTravelVariantsString("Санкт-Петербург - Калининград");
            Assert::IsTrue(s.find("Морской") != std::string::npos);
            Assert::IsTrue(s.find("Воздушный") != std::string::npos);
        }

        TEST_METHOD(Task3_RouteWithoutVariants_ReturnsEmptyList)
        {
            TransportCompany company = BuildSampleCompany();
            const std::vector<TransportType> variants = company.GetTravelVariantsForRoute("Неизвестный");
            Assert::IsTrue(variants.empty());
        }

        TEST_METHOD(Task4_CalculateCost_RegularClientReceivesDiscount)
        {
            TransportCompany company = BuildSampleCompany();
            const CostCalculationResult resRegular = company.CalculateShippingCost("Москва - Санкт-Петербург", TransportType::Road, 10.0, "ПАО Северсталь");
            Assert::IsTrue(resRegular.isRegularClient);
            Assert::AreEqual(15.0, resRegular.discountPercent, 0.001);
            Assert::IsTrue(resRegular.discountAmount > 0.0);
            Assert::AreEqual(resRegular.subtotal - resRegular.discountAmount, resRegular.finalCost, 0.01);
        }

        TEST_METHOD(Task4_CalculateCost_NonRegularClientZeroDiscount)
        {
            TransportCompany company = BuildSampleCompany();
            const CostCalculationResult resNormal = company.CalculateShippingCost("Москва - Санкт-Петербург", TransportType::Road, 10.0, "ИП Обычный");
            Assert::IsFalse(resNormal.isRegularClient);
            Assert::AreEqual(0.0, resNormal.discountPercent, 0.001);
            Assert::AreEqual(0.0, resNormal.discountAmount, 0.001);
            Assert::AreEqual(resNormal.subtotal, resNormal.finalCost, 0.01);
        }

        TEST_METHOD(Task4_CalculateCost_UnknownRouteReturnsErrorExplanation)
        {
            TransportCompany company = BuildSampleCompany();
            const CostCalculationResult res = company.CalculateShippingCostWithDiscount("Несуществующий", TransportType::Road, 1.0, false, 0.0);
            Assert::IsTrue(res.explanation.find("не найден") != std::string::npos);
        }

        TEST_METHOD(Task5_GetCargoTurnover_AggregatesTonsAndTonKilometers)
        {
            TransportCompany company = BuildSampleCompany();
            const RouteTurnoverSummary summary = company.GetCargoTurnoverForRoute("Москва - Санкт-Петербург");

            Assert::AreEqual(static_cast<size_t>(2), summary.totalShipmentsCount);
            Assert::AreEqual(30.0, summary.totalWeightTons, 0.001);

            Assert::AreEqual(21000.0, summary.totalTurnoverTkm, 0.001);

            Assert::AreEqual(115000.0, summary.totalRevenue, 0.001);
        }

        TEST_METHOD(Task5_GetCargoTurnover_EmptyForRouteWithoutShipments)
        {
            TransportCompany company = BuildSampleCompany();
            const RouteTurnoverSummary summary = company.GetCargoTurnoverForRoute("Санкт-Петербург - Калининград");
            Assert::AreEqual(static_cast<size_t>(0), summary.totalShipmentsCount);
            Assert::AreEqual(0.0, summary.totalWeightTons, 0.001);
            Assert::AreEqual(0.0, summary.totalTurnoverTkm, 0.001);
        }
    };
}
