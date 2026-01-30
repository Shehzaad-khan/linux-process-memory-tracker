# Linux Process Memory Tracker

A Linux systems project that combines a kernel module and user-space program to analyze process behavior and virtual memory usage using the `/proc` filesystem. This tool tracks RSS (Resident Set Size), dirty pages, heap allocation, and parent–child process relationships.

## 🎯 Project Overview

This project demonstrates low-level Linux system programming concepts including:
- Kernel module development
- Process creation and management using `fork()`
- Virtual memory analysis via `/proc` filesystem
- Parent-child process relationships
- Dynamic memory allocation tracking

## 📂 Project Structure

```
linux-process-memory-tracker/
├── User-Space.c          # User-space program that creates child processes and analyzes memory
├── process_tracker.c     # Kernel module for process tracking
└── Makefile.mak         # Build configuration for kernel module
```

## 🔧 Components

### 1. User-Space Program (`User-Space.c`)

The user-space application creates multiple child processes and tracks their memory usage:

- **Creates 3 child processes** using `fork()`
- Each child allocates **1 MB of dynamic memory**
- Analyzes memory mappings using `/proc/[pid]/maps` and `/proc/[pid]/smaps`
- Displays detailed memory statistics including:
  - Virtual address ranges
  - Memory size in KB
  - RSS (Resident Set Size)
  - Dirty pages
  - Memory permissions
  - Memory region mappings

### 2. Kernel Module (`process_tracker.c`)

A basic Linux kernel module that:
- Loads into the kernel space
- Logs initialization and cleanup events
- Provides foundation for kernel-level process tracking

## 🚀 Building and Running

### Prerequisites

```bash
# Install kernel headers (Ubuntu/Debian)
sudo apt-get install linux-headers-$(uname -r) build-essential

# Install kernel headers (Fedora/RHEL)
sudo dnf install kernel-devel kernel-headers
```

### Building the Kernel Module

```bash
# Build the kernel module
make -f Makefile.mak

# Load the module
sudo insmod process_tracker.ko

# Verify module is loaded
lsmod | grep process_tracker

# Check kernel logs
dmesg | tail
```

### Building the User-Space Program

```bash
# Compile the user-space program
gcc -o user_space User-Space.c

# Run the program
./user_space
```

### Cleanup

```bash
# Unload the kernel module
sudo rmmod process_tracker

# Clean build artifacts
make -f Makefile.mak clean
rm user_space
```

## 📊 Sample Output

When running the user-space program, you'll see output similar to:

```
Parent PID: 12345
 |-Child PID: 12346 (PPID: 12345)
 |-Dynamic Memory Address: 0x7f8a5c000000
12346:
Address            Kbytes  RSS  Dirty  Mode  Mapping
7f8a5c000000-...   1024    1024  1024   rw-p  [heap]
...
```

## 🎓 Learning Objectives

This project helps understand:
- **Process Management**: Creating and managing processes in Linux
- **Virtual Memory**: How Linux manages process memory
- **Kernel Programming**: Basics of Linux kernel module development
- **System Calls**: Interaction between user space and kernel space
- **File System Interface**: Using `/proc` for process introspection

## 📖 Technical Details

### Memory Tracking via /proc

The program reads from:
- `/proc/[pid]/maps` - Virtual memory areas of a process
- `/proc/[pid]/smaps` - Detailed memory statistics

### Key Metrics Tracked

- **Size (Kbytes)**: Total virtual memory size of the region
- **RSS**: Resident Set Size (physical memory actually in RAM)
- **Dirty**: Pages modified but not yet written to disk
- **Mode**: Memory permissions (read, write, execute, private/shared)

## ⚙️ System Requirements

- Linux operating system (tested on kernel 5.x+)
- GCC compiler
- Kernel headers matching your kernel version
- Root privileges (for loading kernel modules)

## 👤 Author

**Mohammed Shehzaad Khan**

## 📝 License

This project is developed for educational purposes.

## 🔗 References

- [Linux Kernel Module Programming Guide](https://tldp.org/LDP/lkmpg/2.6/html/)
- [proc(5) Manual Page](https://man7.org/linux/man-pages/man5/proc.5.html)
- [Understanding Linux Virtual Memory](https://www.kernel.org/doc/html/latest/admin-guide/mm/index.html)

## 🤝 Contributing

Feel free to fork this project and submit pull requests for improvements or bug fixes!

---

**Note**: Loading kernel modules requires careful attention to system stability. Always test in a safe environment.