#include "EmmV5Lib.h"

template <typename SerialType>
EmmV5Lib<SerialType>::EmmV5Lib(SerialType& serial, uint8_t addr, long baudrate) 
    : _serial(serial),  _address(addr), _baudrate(baudrate){}

/**
 * @brief 初始化串口通信
 * @note 如果需要修改串口引脚，请在begin函数之前进行
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::begin() {
    _serial.begin(_baudrate);
    Serial.println("Serial initialized");
}

/**
 * @brief 设置设备地址
 * @param addr 新的设备地址
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::setAddress(uint8_t addr) {
    _address = addr;
}

/**
 * @brief 发送命令到设备
 * @param cmd 命令数组
 * @param length 命令长度
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::writeCommand(const uint8_t* cmd, size_t length) {
    _serial.write(cmd, length);
}


/**
 * @brief 发送命令并等待响应
 * @param cmd 命令数组
 * @param length 命令长度
 * @return 如果命令成功执行返回true，否则返回false
 */
template <typename SerialType>
bool EmmV5Lib<SerialType>::sendCommandAndWaitForResponse(const uint8_t* cmd, size_t length) {
    writeCommand(cmd, length);

    uint8_t response[4];
    size_t responseLength = 0;
    unsigned long startTime = millis();

    while (millis() - startTime < 1000) {
        if (_serial.available()) {
            response[responseLength++] = _serial.read();
            if (responseLength >= 4) {
                break;
            }
        }
    }

    if (responseLength == 4 && response[1] == cmd[1]) {
        if (response[2] == 0x02) {
            Serial.println("Command executed successfully.");
            return true;
        } else if (response[2] == 0xE2) {
            Serial.println("Conditions not met.");
        } else if (response[2] == 0xEE) {
            Serial.println("Error in command.");
        }
    } else {
        Serial.println("Unexpected response:");
        for (size_t i = 0; i < responseLength; ++i) {
            Serial.printf("%02x ", response[i]);
        }
        Serial.println();
    }
    return false;
}

/**
 * @brief 读取系统参数
 * @param s 参数名称
 * @note 参数说明：
 * - `S_VER = 0`：读取固件版本和对应的硬件版本
 * - `S_RL = 1`：读取相电阻和相电感
 * - `S_PID = 2`：读取PID参数
 * - `S_VBUS = 3`：读取总线电压
 * - `S_CPHA = 5`：读取相电流
 * - `S_ENCL = 7`：读取经过线性化校准后的编码器值
 * - `S_TPOS = 8`：读取电机目标位置角度
 * - `S_VEL = 9`：读取电机实时转速
 * - `S_CPOS = 10`：读取电机实时位置角度
 * - `S_PERR = 11`：读取电机位置误差角度
 * - `S_FLAG = 13`：读取使能/到位/堵转状态标志位
 * - `S_Conf = 14`：读取驱动参数
 * - `S_State = 15`：读取系统状态参数
 * - `S_ORG = 16`：读取正在回零/回零失败状态标志位
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::readSysParams(const char* s) {
    uint8_t cmd[16];
    uint8_t i = 0;
    cmd[i++] = _address;

    struct {
        const char* name;
        uint8_t code;
    } func_codes[] = {
        {"S_VER", 0x1F}, {"S_RL", 0x20}, {"S_PID", 0x21}, {"S_VBUS", 0x24},
        {"S_CPHA", 0x27}, {"S_ENCL", 0x31}, {"S_TPOS", 0x33}, {"S_VEL", 0x35},
        {"S_CPOS", 0x36}, {"S_PERR", 0x37}, {"S_FLAG", 0x3A}, {"S_ORG", 0x3B},
        {"S_Conf", 0x42}, {"S_State", 0x43}
    };

    for (const auto& func : func_codes) {
        if (strcmp(s, func.name) == 0) {
            cmd[i++] = func.code;
            break;
        }
    }
    
    cmd[i++] = 0x6B;

    writeCommand(cmd, i);
}

/**
 * @brief 将当前位置重置为零
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::resetCurPosToZero() {
    uint8_t cmd[4] = { _address, 0x0A, 0x6D, 0x6B };
    writeCommand(cmd, 4);
}

/**
 * @brief 重置堵转保护
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::resetClogProtection() {
    uint8_t cmd[4] = { _address, 0x0E, 0x52, 0x6B };
    writeCommand(cmd, 4);
}

/**
 * @brief 修改控制模式
 * @param svF 伺服标志
 * @param ctrl_mode 控制模式
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::modifyCtrlMode(bool svF, uint8_t ctrl_mode) {
    uint8_t cmd[6] = { _address, 0x46, 0x69, static_cast<uint8_t>(svF ? 0x01 : 0x00), ctrl_mode, 0x6B };
    writeCommand(cmd, 6);
}

/**
 * @brief 启用或禁用控制
 * @param state 控制状态
 * @param snF 同步标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::enableControl(bool state, bool snF) {
    uint8_t cmd[6] = { _address, 0xF3, 0xAB, static_cast<uint8_t>(state ? 0x01 : 0x00), static_cast<uint8_t>(snF ? 0x01 : 0x00), 0x6B };
    writeCommand(cmd, 6);
}

/**
 * @brief 速度控制
 * @param vel 速度（正负表示方向）
 * @param acc 加速度
 * @param snF 同步标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::velControl(int16_t vel, uint8_t acc, bool snF) {
    if (vel < -3000) vel = -3000;
    if (vel > 3000) vel = 3000;
    if (acc < 1) acc = 1;
    if (acc > 254) acc = 254;

    uint8_t dir = vel < 0 ? 0x01 : 0x00;
    vel = abs(vel);

    uint8_t cmd[8] = { _address, 0xF6, dir, static_cast<uint8_t>((vel >> 8) & 0xFF), static_cast<uint8_t>(vel & 0xFF), acc, static_cast<uint8_t>(snF ? 0x01 : 0x00), 0x6B };
    writeCommand(cmd, 8);

    Serial.printf("Velocity Control: Direction=%d, Velocity=%d, Acceleration=%d\n", dir, vel, acc);
}

/**
 * @brief 位置控制
 * @param dir 方向
 * @param vel 速度
 * @param acc 加速度
 * @param clk 时钟
 * @param raF 返回标志
 * @param snF 同步标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::posControl(uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF) {
    uint8_t cmd[13] = {
        _address, 0xFD, dir, 
        static_cast<uint8_t>((vel >> 8) & 0xFF), 
        static_cast<uint8_t>(vel & 0xFF), acc, 
        static_cast<uint8_t>((clk >> 24) & 0xFF), 
        static_cast<uint8_t>((clk >> 16) & 0xFF), 
        static_cast<uint8_t>((clk >> 8) & 0xFF), 
        static_cast<uint8_t>(clk & 0xFF),
        static_cast<uint8_t>(raF ? 0x01 : 0x00), 
        static_cast<uint8_t>(snF ? 0x01 : 0x00),
        0x6B
    };
    writeCommand(cmd, 13);
}

/**
 * @brief 立即停止
 * @param snF 同步标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::stopNow(bool snF) {
    uint8_t cmd[5] = { _address, 0xFE, 0x98, static_cast<uint8_t>(snF ? 0x01 : 0x00), 0x6B };
    writeCommand(cmd, 5);
}

/**
 * @brief 同步运动
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::synchronousMotion() {
    uint8_t cmd[4] = { _address, 0xFF, 0x66, 0x6B };
    writeCommand(cmd, 4);
}

/**
 * @brief 设置原点
 * @param svF 伺服标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::originSetO(bool svF) {
    uint8_t cmd[5] = { _address, 0x93, 0x88, static_cast<uint8_t>(svF ? 0x01 : 0x00), 0x6B };
    writeCommand(cmd, 5);
}

/**
 * @brief 修改原点参数
 * @param svF 伺服标志
 * @param o_mode 原点模式
 * @param o_dir 原点方向
 * @param o_vel 原点速度
 * @param o_tm 原点时间
 * @param sl_vel 滑动速度
 * @param sl_ma 滑动最大值
 * @param sl_ms 滑动最小值
 * @param potF 电位计标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::modifyOriginParams(bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF) {
    uint8_t cmd[20] = {
        _address, 0x4C, 0xAE, 
        static_cast<uint8_t>(svF ? 0x01 : 0x00), 
        o_mode, o_dir, 
        static_cast<uint8_t>((o_vel >> 8) & 0xFF), static_cast<uint8_t>(o_vel & 0xFF), 
        static_cast<uint8_t>((o_tm >> 24) & 0xFF), 
        static_cast<uint8_t>((o_tm >> 16) & 0xFF), 
        static_cast<uint8_t>((o_tm >> 8) & 0xFF), 
        static_cast<uint8_t>(o_tm & 0xFF), 
        static_cast<uint8_t>((sl_vel >> 8) & 0xFF), 
        static_cast<uint8_t>(sl_vel & 0xFF), 
        static_cast<uint8_t>((sl_ma >> 8) & 0xFF), 
        static_cast<uint8_t>(sl_ma & 0xFF), 
        static_cast<uint8_t>((sl_ms >> 8) & 0xFF), 
        static_cast<uint8_t>(sl_ms & 0xFF), 
        static_cast<uint8_t>(potF ? 0x01 : 0x00), 
        0x6B
    };
    writeCommand(cmd, 20);
}

/**
 * @brief 原点触发返回
 * @param o_mode 原点模式
 * @param snF 同步标志
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::originTriggerReturn(uint8_t o_mode, bool snF) {
    uint8_t cmd[5] = { _address, 0x9A, o_mode, static_cast<uint8_t>(snF ? 0x01 : 0x00), 0x6B };
    writeCommand(cmd, 5);
}

/**
 * @brief 原点中断
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::originInterrupt() {
    uint8_t cmd[4] = { _address, 0x9C, 0x48, 0x6B };
    writeCommand(cmd, 4);
}

/**
 * @brief 接收数据
 * @param hex_data 接收的数据
 * @param len 数据长度
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::receiveData(char* hex_data, size_t& len) {
    uint8_t rxCmd[128];
    uint8_t i = 0;
    unsigned long lTime = millis(), cTime = lTime;

    while (_serial.available()) {
        if (i < 128) {
            rxCmd[i++] = _serial.read();
            lTime = millis();
        }
    }

    cTime = millis();
    if (cTime - lTime > 100) {
        len = i;
        for (int j = 0; j < i; j++) {
            sprintf(&hex_data[j * 3], "%02x ", rxCmd[j]);
        }
        hex_data[i * 3 - 1] = '\0'; // 移除最后一个空格
    }
}

/**
 * @brief 实时位置
 */
template <typename SerialType>
void EmmV5Lib<SerialType>::realTimeLocation() {
    float pos1 = 0.0, pos2 = 0.0;
    float Motor_Cur_Pos1 = 0.0, Motor_Cur_Pos2 = 0.0;

    readSysParams("S_CPOS");
    delay(1);
    readSysParams("S_CPOS");

    char data1[128] = {0}, data2[128] = {0};
    size_t count1 = 0, count2 = 0;
    receiveData(data1, count1);
    receiveData(data2, count2);

    if (count1 > 0 && count2 > 0 && data1[0] == '0' && data1[1] == '1' && data1[3] == '3' && data2[0] == '0' && data2[1] == '2' && data2[3] == '3') {
        uint32_t pos1 = strtoul(&data1[6], nullptr, 16);
        uint32_t pos2 = strtoul(&data2[6], nullptr, 16);
        
        Motor_Cur_Pos1 = pos1 * 360.0 / 65536.0;
        Motor_Cur_Pos2 = pos2 * 360.0 / 65536.0;

        if (data1[2] == '1') {
            Motor_Cur_Pos1 = -Motor_Cur_Pos1;
        }
        if (data2[2] == '1') {
            Motor_Cur_Pos2 = -Motor_Cur_Pos2;
        }
    }

    Serial.printf("Motor1: %.1f, Motor2: %.1f\n", Motor_Cur_Pos1, Motor_Cur_Pos2);
    delay(1);
}

// Explicit template instantiation for common types
template class EmmV5Lib<HardwareSerial>;
template class EmmV5Lib<SoftwareSerial>;
#ifdef ARDUINO_ARCH_RP2040
template class EmmV5Lib<SerialPIO>;
template class EmmV5Lib<SerialUART>;
#endif