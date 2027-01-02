 














#include <stdint.h>
#include <string.h>

#include "test_drv_helpers.h"
#include "test_util.h"
#include "vbs_drv.h"
#include "vbs_drv_alchemist.h"

static void test_register_and_error_string(void) {
    CHECK(vbs_drv_alchemist_last_error() != NULL,
          "alchemist last-error string is non-NULL");
    CHECK(vbs_drv_alchemist_register() == VBS_DRV_OK,
          "alchemist register succeeds");
    CHECK(vbs_drv_alchemist_register() == VBS_DRV_OK,
          "alchemist register is idempotent");
}

static void test_probe_and_open(void) {
     

    vbs_drv_device_info_t infos[VBS_DRV_MAX_DEVICES];
    size_t count = test_probe_devices(infos, VBS_DRV_MAX_DEVICES);

     

    size_t alchemist_index = (size_t)-1;
    for (size_t i = 0; i < count; i++) {
        if (infos[i].pci_vendor_id == VBS_DRV_ALCHEMIST_PCI_VENDOR) {
            alchemist_index = i;
            break;
        }
    }

    if (alchemist_index == (size_t)-1) {
         

        test_open_fails_gracefully(count);
        return;
    }

     

    CHECK(infos[alchemist_index].name[0] != '\0', "Alchemist device has a name");
    CHECK(infos[alchemist_index].pci_device_id != 0,
          "Alchemist device has a PCI device id");
    CHECK(strstr(infos[alchemist_index].name, "Alchemist") != NULL,
          "Alchemist device name mentions Alchemist");
    printf("  (Alchemist device %zu: %s, %llu MiB)\n", alchemist_index,
           infos[alchemist_index].name,
           (unsigned long long)(infos[alchemist_index].memory_bytes >> 20));

    vbs_drv_device_t *dev =
        test_open_device(alchemist_index, "alchemist");
    if (!dev) return;

     
    test_buffer_roundtrip(dev);
    test_close_device(dev);
}

int main(void) {
     


    test_probe_and_open();
    test_register_and_error_string();
    TEST_SUMMARY("test_alchemist_probe");
}
