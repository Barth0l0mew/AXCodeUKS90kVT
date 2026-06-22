/**
 * \file pou1.cpp
 * \brief Файл пользовательской POU
 * \details
 * Файл должен включать строки
 * \code{.cpp}
 * #include "pou_manager.h"
 * using namespace plc;
 * \endcode
 * для доступа ко всем функциям программируемого контроллера
 */

#include "pou_manager.h"

using namespace plc;

int setInput1 = 0;
int setInput2 = 0;
DiscreteOutput do1 (cpu_io,CPU_DOUTPUT1); //индикация
DiscreteOutput do2 (cpu_io, CPU_DOUTPUT2);
AlphaX_DIO module1 (1);
AlphaX_DIO module2 (2);
AlphaX_DIO module3 (3);

ModbusMasterPoll poll{
  module1, module2, module3 
};
ModbusMaster modbus_master ({
  // Номер COM-порта
  .com              = COM1,
  // Список устройств для автоматического опроса
  .devices          = poll,
  // Скорость обмена, бит/с
  .baudrate         = 115200,
  // Четность
  .parity           = COM_PARITY_NONE,
  // Кол-во стоп-битов
  .stop_bits        = 1,
  // Пауза перед отправкой команды опроса (мс)
  .poll_delay       = 0,
  // Пауза после отправки широковещательного запроса (мс)
  .turnaround_delay = 100,
  // Время ожидания ответа (мс)
  .response_timeout = 300,
  // Количество попыток связи
  .failed_attempts  = 3,
  // Время восстановления опроса (мс)
  .restore_timeout  = 3000
});
ModbusBuffer<2> holding_buffer;
ModbusCoilBuffer<26> coil_buffer;
ModbusSlave modbus_slave ({
  // Номер COM-порта
  .com               = COM2,
  // Таблица Holding Registers
  .holding_registers = &holding_buffer,
  // Таблица Input Registers
  .input_registers   = &holding_buffer,
  // Таблица Coils
  .coils             = &coil_buffer,
  // Таблица Discrete Inputs
  .discrete_inputs   = &coil_buffer,
  // Адрес Slave в сети Modbus
  .address           = 2,
  // Скорость обмена, бит/с
  .baudrate          = 115200,
  // Четность
  .parity            = COM_PARITY_NONE,
  // Кол-во стоп-битов
  .stop_bits         = 1,
  // Пауза перед отправкой ответа (мс)
  .poll_delay        = 100
});
ModbusSlave modbus_slave_com3 ({
  // Номер COM-порта
  .com               = COM3,
  // Таблица Holding Registers
  .holding_registers = &holding_buffer,
  // Таблица Input Registers
  .input_registers   = &holding_buffer,
  // Таблица Coils
  .coils             = &coil_buffer,
  // Таблица Discrete Inputs
  .discrete_inputs   = &coil_buffer,
  // Адрес Slave в сети Modbus
  .address           = 3,
  // Скорость обмена, бит/с
  .baudrate          = 115200,
  // Четность
  .parity            = COM_PARITY_NONE,
  // Кол-во стоп-битов
  .stop_bits         = 1,
  // Пауза перед отправкой ответа (мс)
  .poll_delay        = 100
});

DiscreteInput mDi1 (module1, module1.DINPUT_CHANNEL1); //Открто Эл1
DiscreteInput mDi2 (module1, module1.DINPUT_CHANNEL2); //Закрыто Эл1
DiscreteInput mDi3 (module1, module1.DINPUT_CHANNEL3); //Заклинивание Эл1
DiscreteInput mDi4 (module1, module1.DINPUT_CHANNEL4);  //Сетть Эл1
DiscreteInput mDi5 (module1, module1.DINPUT_CHANNEL5); //Дистанционный Эл1
DiscreteInput mDi6 (module1, module1.DINPUT_CHANNEL6); //открытие Эл1
DiscreteInput mDi7 (module1, module1.DINPUT_CHANNEL7); //Закрытие Эл1
DiscreteOutput mDo1 (module1, module1.DOUTPUT_CHANNEL1); //команда Открыть 
DiscreteOutput mDo2 (module1, module1.DOUTPUT_CHANNEL2); //команда закртытбь
DiscreteOutput mDo3 (module1, module1.DOUTPUT_CHANNEL3); //команда стоп
DiscreteInput m2Di1 (module2, module2.DINPUT_CHANNEL1); //Открыто эл2
DiscreteInput m2Di2 (module2, module2.DINPUT_CHANNEL2); //Закрыто эл2 
DiscreteInput m2Di3 (module2, module2.DINPUT_CHANNEL3); //Заклинивание эл2
DiscreteInput m2Di4 (module2, module2.DINPUT_CHANNEL4); //Сеть ел2
DiscreteInput m2Di5 (module2, module2.DINPUT_CHANNEL5); //Дистанционный эл2
DiscreteInput m2Di6 (module2, module2.DINPUT_CHANNEL6); //Открытие ел2
DiscreteInput m2Di7 (module2, module2.DINPUT_CHANNEL7); //Закрытие эл2
DiscreteOutput m2Do1 (module2, module2.DOUTPUT_CHANNEL1); //команда открыть эл2
DiscreteOutput m2Do2 (module2, module2.DOUTPUT_CHANNEL2); //Команда закрыть эл2
DiscreteOutput m2Do3 (module2, module2.DOUTPUT_CHANNEL3); //Команда стоп эл2
DiscreteInput m3Di1 (module3, module3.DINPUT_CHANNEL1); //Работа 
DiscreteInput m3Di2 (module3, module3.DINPUT_CHANNEL2); //Сеть 
DiscreteInput m3Di3 (module3, module3.DINPUT_CHANNEL3); //Дистанционный
DiscreteInput m3Di4 (module3, module3.DINPUT_CHANNEL4); //Авария
DiscreteOutput m3Do1 (module3, module3.DOUTPUT_CHANNEL1); //Пуск насоса
DiscreteOutput m3Do2 (module3, module3.DOUTPUT_CHANNEL2); //Пуск насоса

etl::string<10> cmd;
void POU1()
{ 
  /*coil registr
   адресс 
   0 - Открыто Эл1
   1 - Закрыто Эл1
   2 - Заклинивание Эл1
   3 - Сеть Эл1
   4 - Дистанционный режим Эл1
   5 - Открытие Эл1
   6 - Закрытие Эл1
   7 - Команда открыть Эл1
   8 - Команда закрыть Эл1
   9 - Команда стоп Эл1
   10 - Открыто Эл2
   11 - Закрыто Эл2
   12 - Заклинивание Эл2
   13 - Сеть Эл2
   14 - Дистанционный режим Эл2
   15 - Открытие Эл2
   16 - Закрытие Эл2
   17 - Команда открыть Эл2
   18 - Команда закрыть Эл2
   19 - Команда стоп Эл2
   20 - Дистанционный режим насоса
   21 - Питание насоса
   22 - Работа насоса
   23 - Пуск насоса
   24 - Стоп насоса
   25 - Авария насоса
   
  */
    /* Электрозадвижка 1 */
  if (mDi1) {
    coil_buffer.writeCoil(0,1);
    coil_buffer.writeCoil(7,0);
  } else 
  {
    coil_buffer.writeCoil (0,0);
  }
  if (mDi2) {
    coil_buffer.writeCoil(1,1);
    coil_buffer.writeCoil(8,0);
  } else 
  {
    coil_buffer.writeCoil (1,0);
  }
  if (mDi3) {
    coil_buffer.writeCoil(2,1);
  } else 
  {
    coil_buffer.writeCoil (2,0);
  }
  if (mDi4) {
    coil_buffer.writeCoil(3,1);
  } else 
  {
    coil_buffer.writeCoil (3,0);
  }
  if (mDi5) {
    coil_buffer.writeCoil(4,1);
    mDo1 = coil_buffer.readCoil(7);
    mDo2 = coil_buffer.readCoil(8);
    mDo3 = coil_buffer.readCoil(9);
  } else 
  {
    coil_buffer.writeCoil (4,0);
    mDo1 = false;
    mDo2 = false;
    mDo3 = true;
    mDo1 = false;
    coil_buffer.writeCoil (7,0);
    coil_buffer.writeCoil (8,0);
    coil_buffer.writeCoil (9,0);
  }
  if (mDi6) {
    coil_buffer.writeCoil(5,1);
   
  } else 
  {
    coil_buffer.writeCoil (5,0);
    
  }
  if (mDi7) {
    coil_buffer.writeCoil(6,1);
      
  } else 
  {
    coil_buffer.writeCoil (6,0);
  }

/* Электрозадвижка 2 */
if (m2Di1){
  coil_buffer.writeCoil(10,1);
  coil_buffer.writeCoil(17,0);
} else 
{
  coil_buffer.writeCoil(10,0);
}
if (m2Di2){
  coil_buffer.writeCoil(11,1);
  coil_buffer.writeCoil(18,0);
} else
{
  coil_buffer.writeCoil(11,0);
}
if (m2Di3){
  coil_buffer.writeCoil(12,1);
} else
{
  coil_buffer.writeCoil(12,0);
}
if (m2Di4){
  coil_buffer.writeCoil(13,1);
} else 
{
  coil_buffer.writeCoil(13,0);
}
if (m2Di5){
  coil_buffer.writeCoil(14,1);
  m2Do1 = coil_buffer.readCoil(17);
  m2Do2 = coil_buffer.readCoil(18);
  m2Do3 = coil_buffer.readCoil(19);
} else
{
  coil_buffer.writeCoil(14,0);
  m2Do1 = false;
  m2Do2 = false;
  m2Do3 = false;
  coil_buffer.writeCoil (17,0);
  coil_buffer.writeCoil (18,0);
  coil_buffer.writeCoil (19,0);
}
if (m2Di6){
  coil_buffer.writeCoil(15,1);
} else 
{
  coil_buffer.writeCoil(15,0);
}
if (m2Di7){
  coil_buffer.writeCoil(16,1);
} else 
{
  coil_buffer.writeCoil(16,0);
}

/* Насос*/
if (m3Di3) {
  coil_buffer.writeCoil(22,1);
} else {
  coil_buffer.writeCoil(22,0);
}
if (m3Di2){
  coil_buffer.writeCoil(21,1);
} else{
  coil_buffer.writeCoil (21,0);
}
if (m3Di1){
  coil_buffer.writeCoil(20,1);
  m3Do1 = coil_buffer.readCoil (23);
  m3Do2 = coil_buffer.readCoil (24);
} else {
  coil_buffer.writeCoil(20,0);
  coil_buffer.writeCoil(23,0);
  coil_buffer.writeCoil(24,0);
  m3Do1 = false;
  m3Do2 = false;
}
if (m3Di4){
  coil_buffer.writeCoil(25,1);
} else {
  coil_buffer.writeCoil (25,0);
}
  
  if (mDi6 || mDi7 || m2Di6 || m2Di7){
      if (RTC.getSeconds() % 2 == 0){
        do1 = true; 
      } else 
      {
        do1 = false;
      }
  } else {
    do1 =false;
  }
  /*
  bool buf = holding_buffer.readInt(0);
  bool buf_coil = coil_buffer.readCoil(1);
  if (buf){
    print_debug("holding true");
  }
  else {
    print_debug ("holding false");
  }*/
 /* 
  if ( di3.front()  || buf_coil  ){
    holding_buffer.writeBool (0,1);
    holding_buffer.writeUint16 (1,0);
    coil_buffer.writeCoil(1,1);
    print_debug ("Dio port 1 true\r\n");
    coil_buffer.writeCoil(0,true);
    print_debug ("\r\n%d",coil_buffer.readCoil(0));

  }
  if ( di3.back() ){
    holding_buffer.writeBool (0,false);
    coil_buffer.writeCoil(1,0);
    holding_buffer.writeUint16 (1,1);
    print_debug ("Dio port 1 false\r\n");
    coil_buffer.writeCoil(0,0);
    print_debug ("\r\n%d",coil_buffer.readCoil(0));
    
  }
  */
  scan_debug (cmd);
  if (!cmd.empty() )
  { 
    char str[10];
    int newValue=0;
    int result = sscanf(cmd.c_str(),"%s %d", str,  &newValue );
    if (result == 2 )
    { 
      cmd.assign(str);
      if (cmd == "sp1")
      {
        setInput1 = newValue;
        print_debug ("New setInput2 = %d\r\n",setInput1);
      } else if (cmd == "sp2")
      {
        setInput2 = newValue;
        print_debug ("New setInput2 = %d\r\n",setInput2);
      } else 
      {
        print_debug ("spX invalid");
      }
    }
     else 
    {
      print_debug ("Format comand invalid \r\n");
    }
  }
   /* do1 = false;
    do2 = false;
    if (setInput1 > setInput2)
    {
      do1 = true;
    } else if (setInput1 < setInput2)
    {
      do2 = true;
    } else 
    {
      if (RTC.getSeconds() % 2 == 0){
        do1 = true; 
      } else 
      {
        do2 = true;
      }
      
    }
  */


 /* static bool init = false;
  if (!init)
  {
    init = true;
    // Инициализация переменных данной POU
    // Код в этом блоке выполнится 1 раз
    
  }

  // Код, выполняемый циклически:
  print_debug("Hello!\n\r");
*/
}
