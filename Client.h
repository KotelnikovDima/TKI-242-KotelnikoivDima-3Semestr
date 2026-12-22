#pragma once
#include <string>

/**
 * @brief Клиент транспортной компании (физическое или юридическое лицо).
 */
class Client {
public:
    /**
     * @brief Конструктор клиента по умолчанию.
     */
    Client();

    /**
     * @brief Конструктор клиента.
     * @param name             ФИО или название компании.
     * @param phone            Контактный телефон.
     * @param isRegular        Является ли постоянным клиентом.
     * @param discountPercent  Процент скидки (для постоянных клиентов, например 10.0 = 10%).
     */
    Client(const std::string& name,
           const std::string& phone,
           const bool isRegular = false,
           const double discountPercent = 0.0);

    /**
     * @brief Возвращает имя/наименование клиента.
     * @return Константная ссылка на имя клиента.
     */
    const std::string& GetName() const noexcept;

    /**
     * @brief Возвращает контактный телефон клиента.
     * @return Константная ссылка на номер телефона.
     */
    const std::string& GetPhone() const noexcept;

    /**
     * @brief Устанавливает контактный телефон клиента.
     * @param phone Новый номер телефона.
     */
    void SetPhone(const std::string& phone);

    /**
     * @brief Проверяет, является ли клиент постоянным.
     * @return true, если клиент постоянный; иначе false.
     */
    bool IsRegular() const noexcept;

    /**
     * @brief Возвращает процент скидки клиента.
     * @return Размер скидки в процентах (0..100).
     */
    double GetDiscountPercent() const noexcept;

    /**
     * @brief Устанавливает статус постоянного клиента и процент скидки.
     * @param regular         Признак постоянного клиента.
     * @param discountPercent Процент скидки (по умолчанию 10.0).
     */
    void SetRegular(const bool regular, const double discountPercent = 10.0) noexcept;

    /**
     * @brief Возвращает информацию о клиенте.
     * @return Строка с данными клиента.
     */
    std::string GetInfo() const;

private:
    /**
     * @brief ФИО или наименование компании-клиента
     */
    std::string name_;

    /**
     * @brief Контактный номер телефона
     */
    std::string phone_;

    /**
     * @brief Признак постоянного клиента
     */
    bool isRegular_;

    /**
     * @brief Процент постоянной скидки (0..100)
     */
    double discountPercent_;
};
