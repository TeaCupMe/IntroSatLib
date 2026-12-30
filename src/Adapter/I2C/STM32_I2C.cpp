
#define ISL_INTERNAL
#include "Adapter/I2C/I2CAdapter.h"

#if defined(HAL_I2C_MODULE_ENABLED) && !defined(ARDUINO)

#include <Adapter/STM32/STM32_I2C_Err.h>
#include "Logger.h"

ISL_StatusTypeDef IntroSatLib::interfaces::I2CAdapter::innerIsReady(uint8_t deviceAddress)
{
	LOG_I2C_ADDRESS();
	logText(": ");
	ISL_StatusTypeDef status = logStatus(
			(ISL_StatusTypeDef) HAL_I2C_IsDeviceReady(_hi2c, deviceAddress << 1, 1, defaultTimeout)
	);
	logText("\n");
	return status;
}

ISL_StatusTypeDef IntroSatLib::interfaces::I2CAdapter::read(uint8_t deviceAddress, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" read ");
	logNumber(nBytes);
	logText("bytes > ");

	ISL_StatusTypeDef status = logStatus(
			static_cast<ISL_StatusTypeDef>(HAL_I2C_Master_Receive(_hi2c, deviceAddress << 1, data, nBytes, defaultTimeout))
	);
	if (status == ISL_StatusTypeDef::ISL_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return status;

}

ISL_StatusTypeDef IntroSatLib::interfaces::I2CAdapter::readMem(uint8_t deviceAddress, uint8_t reg, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" read from memory ");
	logHEX(reg);
	logText(" ");
	logNumber(nBytes);
	logText("bytes > ");
	ISL_StatusTypeDef status = logStatus(
			(ISL_StatusTypeDef) HAL_I2C_Mem_Read(
			_hi2c,
			deviceAddress << 1,
			reg,
			I2C_MEMADD_SIZE_8BIT,
			data,
			nBytes,
			defaultTimeout
		)
	);

	if (status == ISL_StatusTypeDef::ISL_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return status;
}

ISL_StatusTypeDef IntroSatLib::interfaces::I2CAdapter::write(uint8_t deviceAddress, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" write ");
	logNumber(nBytes);
	logText(" bytes ");
	LOG_I2C_BUFFER(", ", data, nBytes);
	logText(" > ");
	ISL_StatusTypeDef status = logStatus(
			(ISL_StatusTypeDef) HAL_I2C_Master_Transmit(_hi2c, deviceAddress << 1, data, nBytes, defaultTimeout)
	);

	if (status == ISL_StatusTypeDef::ISL_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return status;
}

ISL_StatusTypeDef IntroSatLib::interfaces::I2CAdapter::writeMem(uint8_t deviceAddress, uint8_t reg, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" write from memory ");
	logHEX(reg);
	logText(" ");
	logNumber(nBytes);
	logText(" bytes ");
	LOG_I2C_BUFFER(", ", data, nBytes);
	logText(" > ");
	ISL_StatusTypeDef status = logStatus(
			(ISL_StatusTypeDef) HAL_I2C_Mem_Write(
				_hi2c,
				deviceAddress << 1,
				reg,
				I2C_MEMADD_SIZE_8BIT,
				data,
				nBytes,
				defaultTimeout)
	);
	if (status == ISL_StatusTypeDef::ISL_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return status;
}

#endif /* HAL_I2C_MODULE_ENABLED */
