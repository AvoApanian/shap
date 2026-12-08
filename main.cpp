//no AI just hell ... :) enjoy

#include <iostream>
#include <cstring>

class InvalideDimenstion {
public:
		InvalideDimenstion(){
			std::cerr<<"ERROR:invalide dimenstion are u stupide ?... "<<std::endl;
		}

};

class Socketfaile {
public:
	Socketfaile (long fd){
		std::cerr<<"ERROR:socket failed ... good luck haha.."<<fd<<std::endl;
	}
};

class ConnectFail {
public:
	ConnectFail (long result){
		std::cerr<<"ERROR:socket failed .. good luck"<<result<<std::endl;
	}
};

class Drawable {
private:
	int x;
	int y;

	long socket_fd = -1;
	
	unsigned short sunFamily = 1;
	char sunPath[108] = "/run/user/1000/wayland-1";

	long newSocketSyscall = 41;
	long connectSyscall = 42;
	long closeSyscall = 3;
	long writeSyscall = 1;
	long readSyscall = 0;
	long sendmsgSyscall = 46;

	long mmapSyscall = 9;
	long munmapSyscall = 11;
	long protRead = 1;
	long protwrite = 2;
	long mapShared = 1;
	void* sharedBuffer = nullptr;
	long sharedSize = 0;

	long newsocket() const {
        	long result;

        	asm volatile(
            	"syscall"
            	: "=a"(result)
            	: "0"(newSocketSyscall),
            	  "D"(sunFamily),
            	  "S"(1L),  
            	  "d"(0L)    
            	: "rcx", "r11", "memory"
        	);

        	return result;
    	}

	long connectSocket (long fd) const {
    		long result;

		char socketAddress[110];

		socketAddress[0] = sunFamily & 0xFF;
		socketAddress[1] = (sunFamily >>8) & 0xFF;

		for (int i = 0;i<108;++i){
			socketAddress[i+2] = sunPath[i];
		}

		asm volatile(
			"syscall"
			: "=a"(result)
			: "0"(connectSyscall),
			  "D"(fd),
			  "S"(socketAddress),
			  "d"(110L)
			:"rcx","r11","memory"
				
		);
		return result;
    	}

	long closeSocket(long fd) const {
		long result;
		asm volatile (
			"syscall"
			:"=a"(result)
			:"0"(closeSyscall),
			  "D"(fd)
			:"rcx","r11","memory"
		);
		return result;
	}

	
	long writeSocket(long fd,const unsigned int* message,long size) const {
		long result;

		asm volatile(
			"syscall"
			:"=a"(result)
			:"0"(writeSyscall),
			"D"(fd),
			"S"(message),
			"d"(size)
			:"rcx","r11","memory"		
		);

		return result;
	}

	long bindGlobal(unsigned int globalName, const char* interfaceName, unsigned int version, unsigned int newId) const {
		unsigned int message[16] = {};

		unsigned int stringLength = std::strlen(interfaceName) + 1;
		unsigned int paddedSize = (stringLength + 3) & ~3U;
		unsigned int size = 24 + paddedSize;

		message[0] = 2;
		message[1] = (size << 16) | 0;
		message[2] = globalName;
		message[3] = stringLength;

		std::memcpy(&message[4], interfaceName, stringLength);

		message[4 + paddedSize / 4] = version;
		message[5 + paddedSize / 4] = newId;

		return writeSocket(socket_fd, message, size);
	}


	long sendMessageWithFd(long socketFd, const unsigned int* message, long size, long fd) const {
		struct Iovec {
			void* iov_base;
			unsigned long iov_len;
		};

		struct MessageHeader {
			void* msg_name;
			unsigned int msg_namelen;
			unsigned int padding;
			Iovec* msg_iov;
			unsigned long msg_iovlen;
			void* msg_control;
			unsigned long msg_controllen;
			int msg_flags;
			int padding2;
		};

		struct ControlHeader {
			unsigned long cmsg_len;
			int cmsg_level;
			int cmsg_type;
		};

		long result;

		Iovec vector = {
			const_cast<unsigned int*>(message),
			static_cast<unsigned long>(size)
		};

		alignas(unsigned long) char control[24] = {};

		ControlHeader* header = reinterpret_cast<ControlHeader*>(control);

		header->cmsg_len = 20;
		header->cmsg_level = 1;
		header->cmsg_type = 1;

		int descriptor = static_cast<int>(fd);

		std::memcpy(control + 16, &descriptor, sizeof(descriptor));

		MessageHeader messageHeader = {};

		messageHeader.msg_iov = &vector;
		messageHeader.msg_iovlen = 1;
		messageHeader.msg_control = control;
		messageHeader.msg_controllen = sizeof(control);

		asm volatile (
			"syscall"
			: "=a"(result)
			: "0"(sendmsgSyscall),
			  "D"(socketFd),
			  "S"(&messageHeader),
			  "d"(0L)
			: "rcx", "r11", "memory"
		);

		return result;
	}

	long readSocket(long fd,unsigned int* message,long size) const {
		long result;

		asm volatile (
			"syscall"
			:"=a"(result)
			:"0"(readSyscall),
			"D"(fd),
			"S"(message),
			"d"(size)
			:"rcx","r11","memory"		
		);

		return result;
	}


	long createSharedMemory () const {
		long result;
		
		const char name[] = "shape-buffer";

		asm volatile (
			"syscall"
			:"=a"(result)
			:"0"(319L),
			"D"(name),
			"S"(1L)
			:"rcx","r11","memory"		
		);
	
		return result;
	}

	long resizeSharedMemory(long fg,long size) const {
		long result;

		asm volatile (
			"syscall"
			:"=a"(result)
			:"0"(77L),
			"D"(fg),
			"S"(size)
			:"rcx","r11","memory"
		);

		return result;
	}


	long unmapSharedMemory(void* address,long size) const {
		long result;

		asm volatile (
			"syscall"
			: "=a"(result)
			: "0"(munmapSyscall),
			  "D"(address),
			  "S"(size)
			: "rcx","r11","memory"
		);

		return result;
	}

	void* mapSharedMemory(long fd,long size) const {
		long result;

		register long r10 asm("r10") = mapShared;
		register long r8 asm ("r8") = fd;
		register long  r9 asm("r9") = 0;


		asm volatile (
			"syscall"
			:"=a"(result)
			:"0"(mmapSyscall),
			"D"(0L),
			"S"(size),
			"d"(protRead | protwrite),
			"r"(r10),
			"r"(r8),
			"r"(r9)	
			:"rcx","r11","memory"
		);

		if (result < 0 && result >= -4095){
			return nullptr;
		} 

		return reinterpret_cast<void*>(result);
	}

public:
	Drawable(int x, int y) : x(x), y(y) {
        	if (x < 1 || y < 1) {
        	    	throw InvalideDimenstion();
		}

		socket_fd = newsocket();

		if (socket_fd < 0){
			throw Socketfaile(socket_fd);
		}
		
		std::cout<<"Socket create succefully '"<<socket_fd<<"' :)"<<std::endl;

		long result = connectSocket(socket_fd);

		if (result < 0){
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout<<"Connected to Wayland successfully :)"<<std::endl;

		unsigned int message[3] = {
			1,
			(12U << 16) | 1U,
			2
		};

		long registryResult = writeSocket(socket_fd, message, 12);

		if (registryResult != 12) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(registryResult);
		}

		std::cout<<"Wayland registry request sent successfully :)"<<std::endl;
    	
		unsigned int response[1024] = {};
		long readResult = readSocket(socket_fd,response,sizeof(response));
		
		if (readResult < 0){
			std::cerr<<"Wayland read fail"<<std::endl;
			throw ConnectFail(readResult);
		}

		std::cout<<"Wayland responde recuive:"<<readResult<<" byte"<<std::endl;

		unsigned int compositorName = 0;
		unsigned int wmBaseName = 0;
		unsigned int shmName = 0;

		long offset = 0;

		while (offset + 8 <= readResult) {
			unsigned int* event = response + offset / 4;

			unsigned int objectId = event[0];
			unsigned int header = event[1];

			unsigned int size = header >> 16;
			unsigned int opcode = header & 0xFFFF;

			if (size < 8 || offset + size > readResult) {
				break;
			}

			if (objectId == 2 && opcode == 0 && size >= 16) {
				unsigned int name = event[2];
				unsigned int stringLength = event[3];

				unsigned int paddedSize = (stringLength + 3) & ~3U;

				unsigned int versionIndex = 4 + paddedSize / 4;

				if (size >= 20 + paddedSize) {
					char* interfaceName = reinterpret_cast<char*>(&event[4]);

					unsigned int version = event[versionIndex];

					if (std::strcmp(interfaceName, "wl_compositor") == 0) {
						compositorName = name;
					}
					else if (std::strcmp(interfaceName, "xdg_wm_base") == 0) {
						wmBaseName = name;
					}
					else if (std::strcmp(interfaceName, "wl_shm") == 0) {
						shmName = name;
					}

					std::cout << "Interface: " << interfaceName
							  << " | Name: " << name
							  << " | Version: " << version << std::endl;


				}
			}

			offset += size;
		}
	
		std::cout << "wl_compositor: " << compositorName << std::endl;
		std::cout << "xdg_wm_base: " << wmBaseName << std::endl;
		std::cout << "wl_shm: " << shmName << std::endl;

		if (compositorName == 0 || wmBaseName == 0 || shmName == 0) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(-1);
		}

		long compositorResult = bindGlobal(compositorName, "wl_compositor", 1, 3);

		if (compositorResult != 40) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(compositorResult);
		}

		std::cout << "wl_compositor bind sent successfully :)" << std::endl;

		long wmBaseResult = bindGlobal(wmBaseName, "xdg_wm_base", 1, 4);

		if (wmBaseResult != 36) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(wmBaseResult);
		}

		std::cout << "xdg_wm_base bind sent successfully :)" << std::endl;

		long shmResult = bindGlobal(shmName, "wl_shm", 1, 5);

		if (shmResult != 32) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(shmResult);
		}

		std::cout << "wl_shm bind sent successfully :)" << std::endl;
		unsigned int createSurface[3] = {
			3,
			(12U << 16) | 0U,
			6
		};

		result = writeSocket(socket_fd, createSurface, 12);

		if (result != 12) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout << "wl_surface created :)" << std::endl;

		unsigned int createXdgSurface[4] = {
			4,
			(16U << 16) | 2U,
			7,
			6
		};

		result = writeSocket(socket_fd, createXdgSurface, 16);

		if (result != 16) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout << "xdg_surface created :)" << std::endl;

		unsigned int createToplevel[3] = {
			7,
			(12U << 16) | 1U,
			8
		};

		result = writeSocket(socket_fd, createToplevel, 12);

		if (result != 12) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout << "xdg_toplevel created :)" << std::endl;

		const char* title = "My Window";
		unsigned int titleLength = std::strlen(title) + 1;

		unsigned int titleMessage[6] = {};

		titleMessage[0] = 8;
		titleMessage[1] = (24U << 16) | 2U;
		titleMessage[2] = titleLength;

		std::memcpy(&titleMessage[3], title, titleLength);

		result = writeSocket(socket_fd, titleMessage, 24);

		if (result != 24) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout << "Window title sent :)" << std::endl;

		unsigned int commitSurface[2] = {
			6,
			(8U << 16) | 6U
		};

		result = writeSocket(socket_fd, commitSurface, 8);

		if (result != 8) {
			closeSocket(socket_fd);
			socket_fd = -1;
			throw ConnectFail(result);
		}

		std::cout << "Initial surface commit sent :)" << std::endl;

		bool configured = false;

		while (!configured) {
			unsigned int response[1024] = {};

			long readResult = readSocket(socket_fd, response, sizeof(response));

			if (readResult <= 0) {
				closeSocket(socket_fd);
				socket_fd = -1;
				throw ConnectFail(readResult);
			}

			long offset = 0;

			while (offset + 8 <= readResult) {
				unsigned int* event = response + offset / 4;

				unsigned int objectId = event[0];
				unsigned int header = event[1];

				unsigned int size = header >> 16;
				unsigned int opcode = header & 0xFFFF;

				if (size < 8 || offset + size > readResult) {
					break;
				}

				if (objectId == 4 && opcode == 0 && size >= 12) {
					unsigned int serial = event[2];

					unsigned int pong[3] = {
						4,
						(12U << 16) | 3U,
						serial
					};

					writeSocket(socket_fd, pong, 12);
				}
				else if (objectId == 7 && opcode == 0 && size >= 12) {
					unsigned int serial = event[2];

					unsigned int ackConfigure[3] = {
						7,
						(12U << 16) | 4U,
						serial
					};

					result = writeSocket(socket_fd, ackConfigure, 12);

					if (result != 12) {
						closeSocket(socket_fd);
						socket_fd = -1;
						throw ConnectFail(result);
					}

					configured = true;

					std::cout << "Window configure received and acknowledged :)" << std::endl;
				}

				offset += size;
			}
		}


		
		long testFd = createSharedMemory();

		std::cout << "memfd_create returned: " << testFd << std::endl;

		if (testFd < 0) {
			throw ConnectFail(testFd);
		}

		sharedSize = static_cast<long>(x) * y * 4;

		long resizeResult = resizeSharedMemory(testFd, sharedSize);

		std::cout << "ftruncate returned: " << resizeResult << std::endl;

		if (resizeResult < 0) {
			closeSocket(testFd);
			throw ConnectFail(resizeResult);
		}

		sharedBuffer = mapSharedMemory(testFd, sharedSize);

		std::cout << "mmap returned: " << sharedBuffer << std::endl;

		if (sharedBuffer == nullptr) {
			closeSocket(testFd);
			throw ConnectFail(-1);
		}

		unsigned int* pixels = static_cast<unsigned int*>(sharedBuffer);

		for (long i = 0; i < static_cast<long>(x) * y; ++i) {
			pixels[i] = 0xFF00FFFF;
		}

		std::cout << "Cyan pixels written successfully :)" << std::endl;

		unsigned int createPool[4] = {
			5,
			(16U << 16) | 0U,
			9,
			static_cast<unsigned int>(sharedSize)
		};

		result = sendMessageWithFd(socket_fd, createPool, 16, testFd);

		closeSocket(testFd);

		if (result != 16) {
			throw ConnectFail(result);
		}

		std::cout << "wl_shm_pool created with SCM_RIGHTS :)" << std::endl;

		unsigned int createBuffer[8] = {
			9,
			(32U << 16) | 0U,
			10,
			0,
			static_cast<unsigned int>(x),
			static_cast<unsigned int>(y),
			static_cast<unsigned int>(x * 4),
			0
		};

		result = writeSocket(socket_fd, createBuffer, 32);

		if (result != 32) {
			throw ConnectFail(result);
		}

		std::cout << "wl_buffer created :)" << std::endl;

		unsigned int destroyPool[2] = {
			9,
			(8U << 16) | 1U
		};

		result = writeSocket(socket_fd, destroyPool, 8);

		if (result != 8) {
			throw ConnectFail(result);
		}

		unsigned int attachBuffer[5] = {
			6,
			(20U << 16) | 1U,
			10,
			0,
			0
		};

		result = writeSocket(socket_fd, attachBuffer, 20);

		if (result != 20) {
			throw ConnectFail(result);
		}

		std::cout << "Buffer attached to wl_surface :)" << std::endl;

		unsigned int damageSurface[6] = {
			6,
			(24U << 16) | 2U,
			0,
			0,
			static_cast<unsigned int>(x),
			static_cast<unsigned int>(y)
		};

		result = writeSocket(socket_fd, damageSurface, 24);

		if (result != 24) {
			throw ConnectFail(result);
		}

		unsigned int commitBuffer[2] = {
			6,
			(8U << 16) | 6U
		};

		result = writeSocket(socket_fd, commitBuffer, 8);

		if (result != 8) {
			throw ConnectFail(result);
		}

		std::cout << "Surface committed! Window should be visible :)" << std::endl;

	}


	void run() const {
		bool running = true;

		while (running) {
			unsigned int response[1024] = {};

			long readResult = readSocket(socket_fd, response, sizeof(response));

			if (readResult <= 0) {
				std::cerr << "Wayland connection closed: " << readResult << std::endl;
				break;
			}

			long offset = 0;

			while (offset + 8 <= readResult) {
				unsigned int* event = response + offset / 4;

				unsigned int objectId = event[0];
				unsigned int header = event[1];

				unsigned int size = header >> 16;
				unsigned int opcode = header & 0xFFFF;

				if (size < 8 || offset + size > readResult) {
					break;
				}

				if (objectId == 4 && opcode == 0 && size >= 12) {
					unsigned int pong[3] = {
						4,
						(12U << 16) | 3U,
						event[2]
					};

					writeSocket(socket_fd, pong, 12);
				}
				else if (objectId == 7 && opcode == 0 && size >= 12) {
					unsigned int ackConfigure[3] = {
						7,
						(12U << 16) | 4U,
						event[2]
					};

					writeSocket(socket_fd, ackConfigure, 12);
				}
				else if (objectId == 8 && opcode == 1) {
					std::cout << "Window close requested :)" << std::endl;
					running = false;
				}

				offset += size;
			}
		}
	}


    	~Drawable() {
		if (sharedBuffer != nullptr) {
			unmapSharedMemory(sharedBuffer, sharedSize);
		}

		if (socket_fd >= 0){
			closeSocket(socket_fd);
		}
	}

    	virtual void draw() const {
    		std::cout << "Drawing bro..." << std::endl;
    		std::cout<<"let me cook"<<std::endl;
	}


protected:
	unsigned int* getPixels() const {
		return static_cast<unsigned int*>(sharedBuffer);
	}

	void present() const {
		unsigned int damageSurface[6] = {
			6,
			(24U << 16) | 2U,
			0,
			0,
			static_cast<unsigned int>(x),
			static_cast<unsigned int>(y)
		};

		writeSocket(socket_fd, damageSurface, 24);

		unsigned int commitBuffer[2] = {
			6,
			(8U << 16) | 6U
		};

		writeSocket(socket_fd, commitBuffer, 8);
	}


	int getWidth() const {
		return x;
	}

	int getHeight() const {
		return y;
	}

};

class Circle:public Drawable {
private:
	int centerX;
	int centerY;
	int radius;



public:
	Circle(int width,int height):Drawable(width,height){
		centerX = width / 2;
		centerY = height / 2;
		radius = (width < height ? width : height) /4;
	}

	void draw() const override {
		unsigned int* pixels = getPixels();

		for (int y = 0; y < getHeight(); ++y) {
			for (int x = 0; x < getWidth(); ++x) {

				int dx = x - centerX;
				int dy = y - centerY;

				int distance = dx * dx + dy * dy;
				int radiusSquared = radius * radius;

				if (distance <= radiusSquared) {
					pixels[y * getWidth() + x] = 0xFF00FFFF;
				}
				else {
					pixels[y * getWidth() + x] = 0xFF000000;
				}
			}
		}

		present();
	}
};

int main() {
	try {
		Circle window(800, 600);
		window.draw();
		window.run();
	}
	catch (...) {
		return 1;
	}

	return 0;
}
