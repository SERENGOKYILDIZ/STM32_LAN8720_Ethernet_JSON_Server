# STM32 LAN8720 Ethernet JSON Server

This project implements a **TCP JSON server** using the STM32F407VGT6 microcontroller and LAN8742 (LAN8720) PHY chip over an Ethernet connection. It provides **TCP server functionality** for JSON-based sensor data communication and includes a **Python client** for PC interaction.

## 🚀 Features

- **STM32F407VGT6** ARM Cortex-M4 microcontroller (168 MHz)  
- **LAN8742** Ethernet PHY chip (RMII interface)  
- **LwIP Stack** with TCP/IP protocol support  
- **TCP JSON Server** (Port 5000) - Responds to `/DATA` requests with JSON sensor data
- **Web Server Framework** (Port 80) - LED control via HTTP (optional)
- **Python Client** - PC-side JSON data retrieval and display
- **PA0 Button** - Triggers generation of random sensor values
- **Static IP** configuration (192.168.0.50)  
- **USART Debug** support (115200 baud)  
- **Hardware Checksum** calculation  
- **DMA** based data transfer  
- **Zero-copy Ethernet Driver** for efficient data transfer  
- **Automatic Link Detection** with real-time monitoring  
- **ICMP Support** for ping functionality  
- **Bare-metal implementation** (no RTOS required)

## 📋 Hardware Requirements

### Microcontroller
- STM32F407VGT6 (LQFP100 package)  
- 168 MHz system clock  
- 1 MB Flash, 192 KB RAM  

### Ethernet Connections (RMII)
| Pin | Function | Description |
|-----|----------|-------------|
| PA1 | ETH_REF_CLK | 50 MHz reference clock |
| PA2 | ETH_MDIO | PHY communication data line |
| PA7 | ETH_CRS_DV | Carrier Sense/Data Valid |
| PC1 | ETH_MDC | PHY communication clock line |
| PC4 | ETH_RXD0 | Data receive (bit 0) |
| PC5 | ETH_RXD1 | Data receive (bit 1) |
| PB11 | ETH_TX_EN | Data transmit enable |
| PB12 | ETH_TXD0 | Data transmit (bit 0) |
| PB13 | ETH_TXD1 | Data transmit (bit 1) |

### Other Pins
| Pin | Function | Description |
|-----|----------|-------------|
| PA0 | GPIO_Input | Button input (triggers sensor data generation) |
| PA3 | GPIO_Output | PHY Reset |
| PD12 | GPIO_Output | LED1 |
| PD13 | GPIO_Output | LED2 |
| PD14 | GPIO_Output | LED3 |
| PD15 | GPIO_Output | LED4 |
| PD5 | USART2_TX | Debug output |
| PD6 | USART2_RX | Debug input |

## 🔧 Installation

### 1. Hardware Setup
- Place STM32F407VGT6 on a breadboard  
- Connect LAN8742 PHY chip (RMII interface)  
- Connect push button to PA0
- Connect LEDs to PD12-PD15 (optional)
- Connect Ethernet cable  
- Connect USART2 to computer for debugging  

### 2. Software Setup
```bash
# Clone the project
git clone https://github.com/SERENGOKYILDIZ/STM32_LAN8720_Ethernet_JSON_Server.git
cd STM32_LAN8720_Ethernet_JSON_Server

# Open with STM32CubeIDE
# Compile and upload the project
```

### 3. Network Configuration
- Connect your PC to 192.168.0.x network  
- STM32 IP address: **192.168.0.50**  
- Subnet mask: **255.255.255.0**  
- Gateway: **192.168.0.1**  

## 🖥️ Usage

### 1. Startup
1. Power on the STM32  
2. Monitor debug output via USART2 (115200 baud)
3. Check Ethernet cable connection  
4. Verify IP configuration in debug output

### 2. TCP JSON Server Usage
The project runs as a TCP server on port 5000. You can request sensor data by sending `/DATA` commands:

**Connect to the server:**
```bash
# Using telnet
telnet 192.168.0.50 5000

# Using netcat
nc 192.168.0.50 5000
```

**Send commands:**
- `/DATA` - Request current sensor data in JSON format

### 3. Python Client Usage
The included Python client automatically connects and requests data:

```bash
cd PYTHON_JSON_SERVER
python main.py
```

### 4. Sensor Data Generation
- Press the **PA0 button** to generate new random sensor values
- Updated values will be sent on the next `/DATA` request

### 5. Debug Output
Via USART2 (115200 baud):
```
STM32 Ethernet Config:
  IP      : 192.168.0.50
  Netmask : 255.255.255.0
  Gateway : 192.168.0.1
Ethernet Link: UP
TCP server started on port 5000
```

### 6. Ping Test
Test network connectivity:
```bash
ping 192.168.0.50
```

## 🧩 JSON Data Format

The server responds to `/DATA` requests with JSON-formatted sensor data:

```json
{
  "sensor1": "TEMP_OK",
  "sensor2": 42,
  "sensor3": 23.56,
  "sensor4": 77
}
```

- `sensor1`: String indicating status (always "TEMP_OK")
- `sensor2`: Integer random value (0-99)
- `sensor3`: Float random value (0.0-99.9)
- `sensor4`: Integer random value (0-499)

## 📁 Project Structure

```
STM32_LAN8720_Ethernet_JSON_Server/
├── STM32_LAN8720_Ethernet_JSON_Server/
│   ├── Core/
│   │   ├── Inc/
│   │   │   ├── main.h
│   │   │   ├── stm32f4xx_hal_conf.h
│   │   │   └── stm32f4xx_it.h
│   │   └── Src/
│   │       ├── main.c                 # Main application
│   │       ├── stm32f4xx_hal_msp.c
│   │       ├── stm32f4xx_it.c
│   │       └── system_stm32f4xx.c
│   ├── Drivers/
│   │   ├── BSP/Components/lan8742/    # PHY driver
│   │   └── STM32F4xx_HAL_Driver/     # HAL library
│   ├── LAN8720 Control/
│   │   ├── tcp_server.c              # TCP JSON server implementation
│   │   └── webserver.c               # Web server implementation (optional)
│   ├── LWIP/
│   │   ├── App/lwip.c                # LwIP configuration
│   │   └── Target/ethernetif.c       # Ethernet interface
│   ├── USART_PRINTF/
│   │   └── Src/usart_printf.c        # Debug printf
│   └── STM32_LAN8720_Ethernet_JSON_Server.ioc  # STM32CubeMX project
├── PYTHON_JSON_SERVER/
│   └── main.py                       # Python TCP JSON client
└── README.md                         # This file
```

## ⚙️ Configuration

### LwIP Settings
- **NO_SYS:** 1 (No RTOS)  
- **LWIP_ETHERNET:** 1 (Ethernet active)  
- **LWIP_ARP:** 1  
- **LWIP_ICMP:** 1 (Ping support)  
- **LWIP_RAW:** 1  
- **CHECKSUM_BY_HARDWARE:** 1  

### System Clock
- **SYSCLK:** 168 MHz  
- **HCLK:** 168 MHz  
- **APB1:** 42 MHz  
- **APB2:** 84 MHz  

### Network Settings
- **IP Address:** 192.168.0.50  
- **Subnet Mask:** 255.255.255.0  
- **Gateway:** 192.168.0.1  
- **MAC Address:** 00:80:E1:00:00:00  

## 🔄 Server Modes

### TCP JSON Server Mode (Default)
The project runs as a TCP JSON server by default. In `main.c`, line 178:
```c
tcp_server_init();                // TCP Server active
```

### Web Server Mode (Optional)
To enable web server mode, comment out TCP server and uncomment web server in `main.c`:
```c
//tcp_server_init();              // TCP Server
webserver_init();                 // Web Server active
```

## 🔍 Testing

### 1. Ping Test
```bash
ping 192.168.0.50
```

### 2. TCP JSON Server Test
```bash
# Connect to TCP server
telnet 192.168.0.50 5000

# Send command
/DATA
```

### 3. Python Client Test
```bash
cd PYTHON_JSON_SERVER
python main.py
```

### 4. Debug Output
Monitor via USART2 to verify system status.

## 🛠️ Development

### Adding New Commands
Edit `LAN8720 Control/tcp_server.c` to add new TCP commands for sensor control.

### Adding New Sensors
Modify the `prepare_json()` function in `main.c` to include additional sensor data.

### Web Server Expansion
Edit `LAN8720 Control/webserver.c` to add new HTTP endpoints and functionality.

## 🐛 Troubleshooting

### Connection Issues
1. Check IP address (192.168.0.50)  
2. Ensure ping works  
3. Verify network configuration  
4. Check Ethernet cable connection

### JSON Data Issues
1. Verify PA0 button connection
2. Check sensor data generation in `main.c`
3. Monitor debug output for errors

### Server Not Starting
1. Check LwIP initialization
2. Verify Ethernet link status
3. Monitor USART2 debug output

## 🔧 Future Improvements

- Add `/SET` command to update sensor values from PC
- Expand web server with LED control via HTTP
- Integrate a GUI to visualize sensor data in real-time
- Add logging and error handling for TCP server connections
- Support multiple simultaneous TCP clients
- Add authentication and security features
- Implement data logging and storage

## 📄 License
MIT License - see LICENSE file.

## 👥 Contributing
1. Fork the project  
2. Create feature branch  
3. Commit changes  
4. Push branch  
5. Open Pull Request  

## 👨‍💻 Author
**Semi Eren Gökyıldız**  
- Email: [gokyildizsemieren@gmail.com](mailto:gokyildizsemieren@gmail.com)  
- GitHub: [SERENGOKYILDIZ](https://github.com/SERENGOKYILDIZ)  
- LinkedIn: [Semi Eren Gökyıldız](https://www.linkedin.com/in/semi-eren-gokyildiz/)