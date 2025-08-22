//=============================================================================
//=============================================================================
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "atomicbuf.h"
//=============================================================================
#ifdef ATOMICBUF_TEST
struct My {
    uint32_t a;
    uint32_t b;
};

AtomicBuf<My> abuf;


volatile uint32_t writer_success[2] = {0};
volatile uint32_t writer_failed[2] = {0};
volatile uint32_t writer_corrupted[2] = {0};

volatile uint32_t reader_success[2] = {0};
volatile uint32_t reader_failed[2] = {0};
volatile uint32_t reader_corrupted[2] = {0};

extern "C" void writer_task(void *arg) {
    int core_id = (int)arg;
    uint32_t cntr = 0;

    while (1) {
        My data;
        data.a = cntr;
        data.b = 2 * cntr;

        // if (abuf.write(data))
        //     writer_success[core_id]++;
        // else
        //     writer_failed[core_id]++;

        abuf.writeWait(data);
        writer_success[core_id]++;
    }
}

extern "C" void reader_task(void *arg) {
    int core_id = (int)arg;
    uint32_t cntr = 0;

    while (1) {
        My data;

        // if (abuf.read(data)) {
        //     if (data.b == 2 * data.a) {
        //         reader_success[core_id]++;
        //         cntr = (cntr + 1) % 1000;
        //     } else {
        //         reader_corrupted[core_id]++;
        //     }
        // } else {
        //     reader_failed[core_id]++;
        // }

        abuf.readWait(data);
        if (data.b == 2 * data.a) {
            reader_success[core_id]++;
            cntr = (cntr + 1) % 1000;
        } else {
            reader_corrupted[core_id]++;
        }
    }
}

extern "C" void stats_task(void *arg) {
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        printf("\nCore0: W=%lu/%lu/%lu R=%lu/%lu/%lu\n",
               writer_success[0], writer_failed[0], writer_corrupted[0],
               reader_success[0], reader_failed[0], reader_corrupted[0]);
        printf("Core1: W=%lu/%lu/%lu R=%lu/%lu/%lu\n",
               writer_success[1], writer_failed[1], writer_corrupted[1],
               reader_success[1], reader_failed[1], reader_corrupted[1]);
    }
}


extern "C" void app_main()
{
    xTaskCreatePinnedToCore(writer_task, "writer0", 2048, (void*)0, 1, NULL, 0);
    xTaskCreatePinnedToCore(reader_task, "reader0", 2048, (void*)0, 1, NULL, 0);

    xTaskCreatePinnedToCore(writer_task, "writer1", 2048, (void*)1, 1, NULL, 1);
    xTaskCreatePinnedToCore(reader_task, "reader1", 2048, (void*)1, 1, NULL, 1);

    xTaskCreatePinnedToCore(stats_task, "stats", 2048, NULL, 1, NULL, 0);
}
//=============================================================================
#endif