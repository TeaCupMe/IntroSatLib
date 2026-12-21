#ifndef PICO_STAND_H_
#define PICO_STAND_H_

#include "Adapter/I2C.h"
#include "Device/I2CDevice.h"
#include "Pico/Stand/Commands.h"

namespace IntroSatLib::Pico {
using namespace IntroSatLib::Pico::Stand;
/**
 * \~russian @brief Класс для работы с поворотным стендом IntroSat.Pico.
 * \~english @brief Class for interfacing with the IntroSat.Pico stand.
 */
class PicoStand : private I2CDevice {
    static const uint8_t I2C_ADDRESS = 0x25; ///< Адрес стенда на шине I2C

public:

    /**
     * \~russian @brief Создать объект поворотного стенда.
     * \~russian @param i2c Интерфейс I2C для обмена данными со стендом.
     * 
     * \~english @brief Create a stand object.
     * \~english @param i2c I2C interface for communicating with the stand.
     */
    PicoStand(interfaces::I2C i2c) : I2CDevice(i2c, I2C_ADDRESS) 
    {}

    using I2CDevice::Init;

    /**
     * \~russian @brief Установить угол поворота.
     * \~russian @param angle Угол поворота в градусах.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Set the rotation angle.
     * \~english @param angle The rotation angle in degrees.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef SetAngle(float angle) {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::SET_ANGLE), reinterpret_cast<uint8_t*>(&angle), sizeof(angle));
    }

    /**
     * \~russian @brief Получить текущий угол поворота.
     * \~russian @return Текущий угол поворота в градусах.
     * 
     * \~english @brief Get the current rotation angle.
     * \~english @return The current rotation angle in degrees.
     */
    float GetAngle() {
        float angle{0.0f};
        ReadRegisterI2C(static_cast<uint8_t>(Commands::GET_ANGLE), reinterpret_cast<uint8_t*>(&angle), sizeof(angle));
        return angle;
    }

    /**
     * \~russian @brief Повернуть стенд по часовой стрелке на указанное количество шагов.
     * \~russian @param steps Количество шагов.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Rotate the stand clockwise by the specified number of steps.
     * \~english @param steps The number of steps.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef StepCW(uint16_t steps)
    {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::STEP_CW), reinterpret_cast<uint8_t*>(&steps), sizeof(steps));
    }

    /**
     * \~russian @brief Повернуть стенд против часовой стрелки на указанное количество шагов.
     * \~russian @param steps Количество шагов.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Rotate the stand counterclockwise by the specified number of steps.
     * \~english @param steps The number of steps.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef StepCCW(uint16_t steps)
    {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::STEP_CCW), reinterpret_cast<uint8_t*>(&steps), sizeof(steps));
    }

    /**
     * \~russian @brief Установить размер шага.
     * \~russian @param step Размер шага.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Set the step size.
     * \~english @param step The step size.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef SetStep(uint16_t step)
    {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::SET_STEP), reinterpret_cast<uint8_t*>(&step), sizeof(step));
    }

    /**
     * \~russian @brief Повернуть стенд относительно текущего положения по часовой стрелке.
     * \~russian @param angle Угол поворота в градусах.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Rotate the stand clockwise relative to the current position.
     * \~english @param angle The rotation angle in degrees.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef RotateCW(float angle)
    {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::ROTATE_REL_CW), reinterpret_cast<uint8_t*>(&angle), sizeof(angle));
    }

    /**
     * \~russian @brief Повернуть стенд относительно текущего положения против часовой стрелки.
     * \~russian @param angle Угол поворота в градусах.
     * \~russian @return ISL_StatusTypeDef Статус обмена данными по I2C.
     * 
     * \~english @brief Rotate the stand counterclockwise relative to the current position.
     * \~english @param angle The rotation angle in degrees.
     * \~english @return ISL_StatusTypeDef I2C communication status.
     */
    ISL_StatusTypeDef RotateCCW(float angle)
    {
        return SetRegisterI2C(static_cast<uint8_t>(Commands::ROTATE_REL_CCW), reinterpret_cast<uint8_t*>(&angle), sizeof(angle));
    }
};

}

#endif /* PICO_STAND_H_ */