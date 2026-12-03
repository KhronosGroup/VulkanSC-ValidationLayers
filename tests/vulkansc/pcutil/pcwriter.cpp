/*
 * Copyright (c) 2026 The Khronos Group Inc.
 * Copyright (c) 2026 RasterGrid Kft.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "../framework/vksc_layer_validation_tests.h"

#include <vulkan/pcutil/pcwriter.hpp>
#include <vulkan/pcutil/pcreader.hpp>

class VkSCPCUtilPCWriter : public VkSCLayerTest {
  public:
    VkPhysicalDeviceProperties phys_dev_props;

    void InitFramework() {
        VkSCLayerTest::InitFramework();

        vksc::GetPhysicalDeviceProperties(Gpu(), &phys_dev_props);
    }

    void TestCreateDevice(const VkPipelineCacheCreateInfo& pipelineCacheCreateInfo) {
        auto object_reservation_info = vku::InitStruct<VkDeviceObjectReservationCreateInfo>();

        object_reservation_info.pipelineCacheCreateInfoCount = 1;
        object_reservation_info.pPipelineCacheCreateInfos = &pipelineCacheCreateInfo;

        auto sc_10_features = vku::InitStruct<VkPhysicalDeviceVulkanSC10Features>(&object_reservation_info);

        float queue_priority = 1.f;
        auto queue_info = vku::InitStruct<VkDeviceQueueCreateInfo>();
        queue_info.queueCount = 1;
        queue_info.pQueuePriorities = &queue_priority;

        auto create_info = vku::InitStruct<VkDeviceCreateInfo>(&sc_10_features);
        create_info.queueCreateInfoCount = 1;
        create_info.pQueueCreateInfos = &queue_info;

        VkDevice device = VK_NULL_HANDLE;

        vksc::CreateDevice(Gpu(), &create_info, nullptr, &device);
        m_errorMonitor->VerifyFound();

        vksc::DestroyDevice(device, nullptr);
    }
};

struct PCWriterTestData {
    PCWriterTestData(uint32_t seed) : seed_(seed) {}

    void GenPipelineEntries(uint32_t pipeline_entry_count, uint32_t shader_stage_count = 0) {
        pipeline_test_datas_.resize(pipeline_entry_count);

        for (uint32_t i = 0; i < pipeline_entry_count; i++) {
            uint32_t uuid[VK_UUID_SIZE / 4]{i, 0x55665566, 0xbeef7ac0, 0xfeedface};
            memcpy(pipeline_test_datas_[i].uuid, uuid, VK_UUID_SIZE);

            GenShaderStages(0, shader_stage_count);
        }
    }

    void GenPipelineJsonData() {
        for (uint32_t i = 0; i < pipeline_test_datas_.size(); i++) {
            std::stringstream ss;
            ss << "{ 'msg' : 'Simple json playload #" << i << "' }";
            pipeline_test_datas_[i].json = ss.str();
        }
    }

    void GenPipelineVendorData(uint32_t vendor_data_size) {
        per_pipeline_vendor_data_size_ = vendor_data_size;

        for (uint32_t i = 0; i < pipeline_test_datas_.size(); i++) {
            pipeline_test_datas_[i].vendor_data.resize(per_pipeline_vendor_data_size_);
            for (uint32_t j = 0; j < pipeline_test_datas_[i].vendor_data.size(); j++) {
                pipeline_test_datas_[i].vendor_data[j] = (seed_ + i + sample_payload[i % sizeof(sample_payload)]) % 0xff;
            }
        }
    }

    void GenShaderStages(uint32_t pipeline_entry_id, uint32_t shader_stage_count) {
        assert(pipeline_entry_id < pipeline_test_datas_.size());
        auto& pipeline_stages = pipeline_test_datas_[pipeline_entry_id].stages;

        pipeline_stages.resize(shader_stage_count);

        for (uint32_t i = 0; i < shader_stage_count; i++) {
            uint32_t code[8]{0x11111111, 0x22222222, 0x33333333, i, 0x55665566, 0x66666666, 0x77887788, 0x88998899};
            pipeline_stages[i].code.resize(sizeof(code));
            memcpy(pipeline_stages[i].code.data(), reinterpret_cast<uint8_t*>(&code[0]), sizeof(code));
        }
    }

    void GenShaderStageVendorData(uint32_t vendor_data_size) {
        per_stage_vendor_data_size_ = vendor_data_size;

        for (auto& pipeline_test_data : pipeline_test_datas_) {
            auto& pipeline_stages = pipeline_test_data.stages;

            for (uint32_t i = 0; i < pipeline_stages.size(); i++) {
                pipeline_stages[i].vendor_data.resize(per_stage_vendor_data_size_);
                for (uint32_t j = 0; j < pipeline_stages[i].vendor_data.size(); j++) {
                    pipeline_stages[i].vendor_data[j] = (seed_ + 17 * i + j + sample_payload[j % sizeof(sample_payload)]) % 0xff;
                }
            }
        }
    }

    void GenGlobalVendorData(size_t size) {
        global_vendor_data_.resize(size);
        for (uint32_t i = 0; i < global_vendor_data_.size(); i++) {
            global_vendor_data_[i] = (seed_ + sample_payload[i % sizeof(sample_payload)]) % 0xff;
        }
    }

    void SetJson(uint32_t pipeline_entry_id, const std::string& payload) { pipeline_test_datas_[pipeline_entry_id].json = payload; }

    void SetImplementationData(uint32_t implementation_data) { implementation_data_ = implementation_data; }

    void SetShaderStageCode(uint32_t pipeline_entry_id, uint32_t shader_stage_id, const std::vector<uint8_t>& code) {
        pipeline_test_datas_[pipeline_entry_id].stages[shader_stage_id].code = code;
    }

    void SetShaderStageCode(uint32_t pipeline_entry_id, uint32_t shader_stage_id, const std::vector<uint32_t>& code) {
        auto& stage_code = pipeline_test_datas_[pipeline_entry_id].stages[shader_stage_id].code;
        stage_code.resize(code.size() * 4);
        memcpy(stage_code.data(), code.data(), stage_code.size());
    }

    uint32_t seed_ = 0;
    uint32_t vendor_id_ = 0x10de;
    uint32_t device_id_ = 0xabcd;
    uint8_t pipeline_cache_uuid_[VK_UUID_SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf};
    uint32_t implementation_data_ = 0xbeef7ac0;

    struct StageTestData {
        std::vector<uint8_t> code;
        std::vector<uint8_t> vendor_data;
    };

    struct PipelineTestData {
        uint8_t uuid[VK_UUID_SIZE];
        std::string json;
        std::vector<uint8_t> vendor_data;
        std::vector<StageTestData> stages;
    };

    std::vector<PipelineTestData> pipeline_test_datas_;

    uint32_t per_pipeline_vendor_data_size_ = 0;
    uint32_t per_stage_vendor_data_size_ = 0;

    std::vector<uint8_t> global_vendor_data_;

    static const uint8_t sample_payload[8];
    static const uint64_t default_cache_size_ = 10 * 1024 * 1024;  // 10 MB
};

const uint8_t PCWriterTestData::sample_payload[8] = {0xde, 0xad, 0xde, 0xad, 0xbe, 0xef, 0x7a, 0xc0};

void WriteTestDataToCache(VKSCPipelineCacheHeaderWriter& pcw, std::vector<uint8_t>& cache, const PCWriterTestData& td) {
    uint32_t pipeline_entry_count_ = uint32_t(td.pipeline_test_datas_.size());

    std::vector<VKSCPipelineEntry*> pipe_store(pipeline_entry_count_);
    pcw.allocatePipelineIndex(pipeline_entry_count_);

    pcw.setImplementationData(td.implementation_data_);

    uint32_t pipeline_index_offset =
        uint32_t(sizeof(VkPipelineCacheHeaderVersionSafetyCriticalOne) + td.global_vendor_data_.size());
    if (td.global_vendor_data_.size()) {
        pcw.setPipelineIndexOffset(pipeline_index_offset);
    }

    memcpy(cache.data() + sizeof(VkPipelineCacheHeaderVersionSafetyCriticalOne), td.global_vendor_data_.data(),
           td.global_vendor_data_.size());

    uint32_t pipeline_index_stride = uint32_t(sizeof(VkPipelineCacheSafetyCriticalIndexEntry) + td.per_pipeline_vendor_data_size_);
    pcw.setPipelineIndexStride(pipeline_index_stride);

    uint32_t stage_index_stride = uint32_t(sizeof(VkPipelineCacheSafetyCriticalIndexEntry) + td.per_stage_vendor_data_size_);
    pcw.setStageIndexStride(stage_index_stride);

    size_t next_pipeline_vendor_data_offset = pipeline_index_offset + sizeof(VkPipelineCacheSafetyCriticalIndexEntry);

    for (uint32_t i = 0; i < pipeline_entry_count_; i++) {
        VKSCPipelineEntry* pe = new VKSCPipelineEntry(td.pipeline_test_datas_[i].uuid, 32 + i * 11);
        auto& pipeline_stages = td.pipeline_test_datas_[i].stages;

        if (td.pipeline_test_datas_[i].json.size()) {
            pe->setJsonCode(td.pipeline_test_datas_[i].json.size(),
                            reinterpret_cast<uint8_t const*>(td.pipeline_test_datas_[i].json.data()));
        }

        memcpy(cache.data() + next_pipeline_vendor_data_offset, td.pipeline_test_datas_[i].vendor_data.data(),
               td.per_pipeline_vendor_data_size_);

        pe->allocateStages(uint32_t(pipeline_stages.size()));

        for (uint32_t stage_id = 0; stage_id < pipeline_stages.size(); stage_id++) {
            pe->setShaderStageCode(stage_id, pipeline_stages[stage_id].code.size(), pipeline_stages[stage_id].code.data());
        }

        pipe_store[i] = pe;
        pcw.setPipelineEntry(i, pe);

        next_pipeline_vendor_data_offset += pipeline_index_stride;
    }

    pcw.writeHeaderSafetyCriticalOne(cache.size(), cache.data());
    pcw.writePipelineIndex(cache.size(), cache.data());

    for (auto& entry : pipe_store) {
        delete entry;
    }

    // since the stageIndexOffset is calculated during writePipelineIndex
    // we have to fill vendor specific stage data here
    {
        VKSCPipelineCacheHeaderReader pcr(cache.size(), cache.data());

        for (const auto& pipeline_test_data : td.pipeline_test_datas_) {
            VkPipelineCacheSafetyCriticalIndexEntry const* pie = pcr.getPipelineIndexEntry(pipeline_test_data.uuid);

            size_t next_stage_vendor_data_offset =
                static_cast<size_t>(pie->stageIndexOffset + sizeof(VkPipelineCacheStageValidationIndexEntry));

            for (uint32_t stage_id = 0; stage_id < pipeline_test_data.stages.size(); stage_id++) {
                const auto& stage_data = pipeline_test_data.stages[stage_id];

                memcpy(cache.data() + next_stage_vendor_data_offset, stage_data.vendor_data.data(), stage_data.vendor_data.size());

                next_stage_vendor_data_offset += pie->stageIndexStride;
            }
        }
    }
}

static std::vector<uint32_t> CompileSPV(const char* spv, const spv_target_env target_env = SPV_ENV_VULKAN_1_2) {
    std::vector<uint32_t> output{};

    spv_binary binary;
    spv_diagnostic diagnostic = nullptr;
    spv_context context = spvContextCreate(target_env);
    spv_result_t error = spvTextToBinaryWithOptions(context, spv, strlen(spv), 0, &binary, &diagnostic);
    spvContextDestroy(context);
    if (error) {
        spvDiagnosticPrint(diagnostic);
        spvDiagnosticDestroy(diagnostic);
        return output;
    }

    output.insert(output.end(), binary->code, binary->code + binary->wordCount);
    spvBinaryDestroy(binary);

    return output;
}

static const std::array<uint8_t, VK_UUID_SIZE> EmulationPipelineCacheUUID = {0x27, 0xA8, 0x32, 0x5A, 0x71, 0x38, 0x4C, 0xA3,
                                                                             0x89, 0x15, 0x68, 0x72, 0xE8, 0x61, 0x42, 0x1A};

#define VK_DEVICE_ID_PORTABLE 0xD19CDA7A

TEST_F(VkSCPCUtilPCWriter, EmptyPipeline) {
    TEST_DESCRIPTION("Create device with empty pipeline cache written by pcwriter");

    RETURN_IF_SKIP(InitFramework());

    std::vector<uint8_t> cache(10 * 1024 * 1024);

    VKSCPipelineCacheHeaderWriter pcw;

    pcw.setVendorID(VK_VENDOR_ID_KHRONOS);
    pcw.setDeviceID(VK_DEVICE_ID_PORTABLE);
    pcw.setPipelineCacheUUID(EmulationPipelineCacheUUID.data());

    pcw.writeHeaderSafetyCriticalOne(cache.size(), cache.data());
    pcw.writePipelineIndex(cache.size(), cache.data());

    VkPipelineCacheCreateInfo pipelineCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pipelineCache.flags = VK_PIPELINE_CACHE_CREATE_READ_ONLY_BIT | VK_PIPELINE_CACHE_CREATE_USE_APPLICATION_STORAGE_BIT;
    pipelineCache.initialDataSize = cache.size();
    pipelineCache.pInitialData = cache.data();

    TestCreateDevice(pipelineCache);
}

TEST_F(VkSCPCUtilPCWriter, ComputePipeline) {
    TEST_DESCRIPTION("Create device with pipeline cache containing compute pipeline written by pcwriter");

    RETURN_IF_SKIP(InitFramework());

    std::vector<uint8_t> cache(PCWriterTestData::default_cache_size_);
    auto compute_spirv = CompileSPV(kSampleComputeShaderSpv);

    PCWriterTestData test_data(__LINE__);
    test_data.GenPipelineEntries(1);
    test_data.GenShaderStages(0, 1);

    test_data.SetJson(0, kSampleComputePipelineJson);
    test_data.SetShaderStageCode(0, 0, compute_spirv);

    VKSCPipelineCacheHeaderWriter pcw;
    WriteTestDataToCache(pcw, cache, test_data);

    VkPipelineCacheCreateInfo pipelineCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pipelineCache.flags = VK_PIPELINE_CACHE_CREATE_READ_ONLY_BIT | VK_PIPELINE_CACHE_CREATE_USE_APPLICATION_STORAGE_BIT;
    pipelineCache.initialDataSize = cache.size();
    pipelineCache.pInitialData = cache.data();

    TestCreateDevice(pipelineCache);
}

TEST_F(VkSCPCUtilPCWriter, GraphicsPipeline) {
    TEST_DESCRIPTION("Create device with pipeline cache containing graphics pipeline written by pcwriter");

    RETURN_IF_SKIP(InitFramework());

    PCWriterTestData test_data(__LINE__);
    test_data.GenPipelineEntries(1);
    test_data.GenShaderStages(0, 2);

    auto vertex_spirv = CompileSPV(kSampleVertexShaderSpv);
    auto fragment_spirv = CompileSPV(kSampleFragmentShaderSpv);

    test_data.SetJson(0, kSampleGraphicsPipelineJson);

    test_data.SetShaderStageCode(0, 0, vertex_spirv);
    test_data.SetShaderStageCode(0, 1, fragment_spirv);

    std::vector<uint8_t> cache(PCWriterTestData::default_cache_size_);

    VKSCPipelineCacheHeaderWriter pcw;
    WriteTestDataToCache(pcw, cache, test_data);

    VkPipelineCacheCreateInfo pipelineCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pipelineCache.flags = VK_PIPELINE_CACHE_CREATE_READ_ONLY_BIT | VK_PIPELINE_CACHE_CREATE_USE_APPLICATION_STORAGE_BIT;
    pipelineCache.initialDataSize = cache.size();
    pipelineCache.pInitialData = cache.data();

    TestCreateDevice(pipelineCache);
}

TEST_F(VkSCPCUtilPCWriter, ComputePipelineMissingSPIRV) {
    TEST_DESCRIPTION("Create device with pipeline cache missing SPIR-V data");

    RETURN_IF_SKIP(InitFramework());

    m_errorMonitor->SetDesiredError("VUID-VkShaderModuleCreateInfo-pCode-08736");

    std::vector<uint8_t> cache(PCWriterTestData::default_cache_size_);

    PCWriterTestData test_data(__LINE__);
    test_data.GenPipelineEntries(1);
    test_data.GenShaderStages(0, 1);

    test_data.SetJson(0, kSampleComputePipelineJson);

    VKSCPipelineCacheHeaderWriter pcw;
    WriteTestDataToCache(pcw, cache, test_data);

    VkPipelineCacheCreateInfo pipelineCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pipelineCache.flags = VK_PIPELINE_CACHE_CREATE_READ_ONLY_BIT | VK_PIPELINE_CACHE_CREATE_USE_APPLICATION_STORAGE_BIT;
    pipelineCache.initialDataSize = cache.size();
    pipelineCache.pInitialData = cache.data();

    TestCreateDevice(pipelineCache);
}

TEST_F(VkSCPCUtilPCWriter, ComputePipelineInvalidSPIRVSize) {
    TEST_DESCRIPTION("Create device with pipeline cache containing invalid size of SPIR-V data");

    RETURN_IF_SKIP(InitFramework());

    m_errorMonitor->SetDesiredError("VUID-VkPipelineCacheStageValidationIndexEntry-codeSize-05086");
    m_errorMonitor->SetDesiredWarning("UNASSIGNED-PipelineCacheData-SpirvDepValMissingInfo");

    std::vector<uint8_t> cache(PCWriterTestData::default_cache_size_);

    PCWriterTestData test_data(__LINE__);
    test_data.GenPipelineEntries(1);
    test_data.GenShaderStages(0, 1);

    test_data.SetJson(0, kSampleComputePipelineJson);

    auto compute_spirv = CompileSPV(kSampleComputeShaderSpv);

    std::vector<uint8_t> spirv_uint8(4 * compute_spirv.size());

    memcpy(spirv_uint8.data(), compute_spirv.data(), spirv_uint8.size());

    spirv_uint8.push_back(0);
    spirv_uint8.push_back(0);

    test_data.SetShaderStageCode(0, 0, spirv_uint8);

    VKSCPipelineCacheHeaderWriter pcw;
    WriteTestDataToCache(pcw, cache, test_data);

    VkPipelineCacheCreateInfo pipelineCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pipelineCache.flags = VK_PIPELINE_CACHE_CREATE_READ_ONLY_BIT | VK_PIPELINE_CACHE_CREATE_USE_APPLICATION_STORAGE_BIT;
    pipelineCache.initialDataSize = cache.size();
    pipelineCache.pInitialData = cache.data();

    TestCreateDevice(pipelineCache);
}
