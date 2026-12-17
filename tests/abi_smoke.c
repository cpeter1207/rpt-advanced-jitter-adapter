/* Load the actual packaged descriptor; no physical hardware or network I/O. */
#include <assert.h>
#include <dlfcn.h>
#include <string.h>
#include "rptadv_jitter_adapter.h"

int main(int argc, char **argv)
{
    assert(argc == 2);
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    assert(library);
    typedef const rptadv_jitter_descriptor_v1 *(*descriptor_fn)(void);
    descriptor_fn descriptor = (descriptor_fn)dlsym(library, "rptadv_jitter_adapter_descriptor_v1");
    assert(descriptor);
    const rptadv_jitter_descriptor_v1 *api = descriptor();
    const char capability[16] = "rptadv.jitter";
    assert(api && api->struct_size == sizeof(*api) && api->abi_version == 1);
    assert(memcmp(api->capability, capability, sizeof(capability)) == 0);
    assert(api->create && api->destroy && api->reset && api->put);
    assert(api->get && api->advance && api->observe && api->set_delays);
    const rptadv_jitter_config_v1 config = {
        .struct_size = sizeof(config), .abi_version = 1, .clock_rate_hz = 8000,
        .minimum_delay = 320, .initial_delay = 800, .maximum_delay = 4000,
        .adjustment_step = 80, .concealment_span = 80,
        .maximum_packets = 32, .maximum_payload_bytes = 8,
    };
    void *context = NULL;
    assert(api->create(&config, &context) == 0 && context);
    const uint8_t sample = 0x5a;
    for (uint64_t timestamp = 0; timestamp < 960; timestamp += 160) {
        const rptadv_jitter_packet_v1 packet = {
            .struct_size = sizeof(packet), .timestamp = timestamp, .span = 160,
            .arrival_ns = timestamp * 125000, .payload = &sample, .length = 1,
        };
        assert(api->put(context, &packet) == 0);
    }
    /* Changing a never-started, already admitted queue preserves its first deadline. */
    assert(api->set_delays(context, 320, 480, 480) == 0);
    rptadv_jitter_result_v1 result = {.struct_size = sizeof(result)};
    uint8_t output[8] = {0};
    assert(api->get(context, 99000000, 160, output, sizeof(output), &result) == 0);
    assert(result.kind == RPTADV_JITTER_NOT_DUE && result.deadline_ns == 100000000);
    for (uint64_t i = 0; i < 6; i++) {
        const uint64_t now = 100000000 + (i < 4 ? i * 10000000 : 40000000 + (i - 4) * 20000000);
        assert(api->get(context, now, 160, output, sizeof(output), &result) == 0);
        assert(result.kind == RPTADV_JITTER_PACKET && result.timestamp == i * 160);
        assert(result.span == 160 && result.length == 1 && output[0] == sample);
        assert(api->advance(context, now, 0) == 0);
    }
    rptadv_jitter_observation_v1 stats = {.struct_size = sizeof(stats)};
    assert(api->observe(context, &stats) == 0);
    assert(stats.delay == 480 && stats.limit_resets == 0 && stats.queued_packets == 0);
    assert(api->set_delays(context, 320, 480, 800) == 0);
    api->destroy(context);
    assert(dlclose(library) == 0);
}
