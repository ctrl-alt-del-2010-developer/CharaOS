#ifndef PCI_NET_H
#define PCI_NET_H

typedef struct {
    unsigned int io_base;
    unsigned char mac[6];
    char name[16];
    int is_up;
} net_device_t;

extern net_device_t ndevs[4];
extern int ndev_count;

void cnd_init();
void net_scan();
void pci_scan();

#endif
