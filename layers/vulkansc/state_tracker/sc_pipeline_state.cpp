/* Copyright (c) 2023-2025 The Khronos Group Inc.
 * Copyright (c) 2023-2025 RasterGrid Kft.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Author: Daniel Rakos <daniel.rakos@rastergrid.com>
 */

#include "sc_pipeline_state.h"
#include "state_tracker/shader_module.h"
#include "state_tracker/state_tracker.h"
#include "utils/shader_utils.h"
#include "utils/spirv_tools_utils.h"
#include "vulkansc/sc_vuid_enums.h"
#include "vulkansc/base64.h"
#include "spirv-tools/optimizer.hpp"

#include <sstream>

namespace vvl::sc {

PipelineJsonData::PipelineJsonData(const PipelineCacheData::Entry& cache_entry) {
    if (cache_entry.JSONDataSize() > 0) {
        const auto get_pipeline_type = [](const VpjData& pipeline_data) {
            const VkBaseInStructure* in_struct =
                reinterpret_cast<const VkBaseInStructure*>(pipeline_data.graphicsPipelineState.pGraphicsPipeline);
            return in_struct->sType;
        };

        data = VpjData{};

        VpjParser parser = vpjCreateParser();
        vpjSetAcceptLegacyInvalidInputData(parser, true);
        parse_ok = vpjParsePipelineJson(parser, cache_entry.JSONData(), &data.value(), &messages);

        if (parse_ok) {
            if (get_pipeline_type(*data) == VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO) {
                const VkGraphicsPipelineCreateInfo* graphics_pipeline =
                    static_cast<const VkGraphicsPipelineCreateInfo*>(data->graphicsPipelineState.pGraphicsPipeline);  

                uint32_t stage_count = graphics_pipeline->stageCount;
                this->entrypoint_name.reserve(stage_count);
                this->specialization_info.reserve(stage_count);
                
                for (uint32_t stage_index = 0; stage_index < stage_count; ++stage_index) {
                    auto stage = graphics_pipeline->pStages[stage_index];
                    this->entrypoint_name.push_back(stage.pName);
                    if (stage.pSpecializationInfo != nullptr) {
                        this->specialization_info.push_back(
                            std::make_unique<vku::safe_VkSpecializationInfo>(stage.pSpecializationInfo));
                    }
                }
            } else if (get_pipeline_type(*data) == VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO) {
                const VkComputePipelineCreateInfo* compute_pipeline =
                    static_cast<const VkComputePipelineCreateInfo*>(data->computePipelineState.pComputePipeline);

                auto stage = compute_pipeline->stage;
                this->entrypoint_name.push_back(stage.pName);
                if (stage.pSpecializationInfo != nullptr) {
                    this->specialization_info.push_back(std::make_unique<vku::safe_VkSpecializationInfo>(stage.pSpecializationInfo));
                }
            } else {
                data = VpjData{};
            }
        } else {
            data = VpjData{};
        }
    }
}

PipelineCache::PipelineCache(const DeviceState& state_data, VkPipelineCache pipeline_cache,
                             const VkPipelineCacheCreateInfo* pCreateInfo)
    : vvl::PipelineCache(pipeline_cache, pCreateInfo), pipelines_() {
    vvl::sc::PipelineCacheData pipeline_cache_data(*pCreateInfo);

    for (uint32_t pipeline_index = 0; pipeline_index < pipeline_cache_data.PipelineIndexCount(); ++pipeline_index) {
        auto cache_entry = pipeline_cache_data.PipelineIndexEntry(pipeline_index);
        if (cache_entry) {
            pipelines_.emplace(cache_entry.PipelineID(), Entry(state_data, cache_entry));
        }
    }
}

PipelineCache::Entry::ShaderStages PipelineCache::Entry::InitShaderStages(const DeviceState& state_data,
                                                                          const PipelineCacheData::Entry& cache_entry) {
    Entry::ShaderStages shader_stages;
    shader_stages.reserve(cache_entry.StageIndexCount());

    for (uint32_t stage_index = 0; stage_index < cache_entry.StageIndexCount(); ++stage_index) {
        auto code = cache_entry.StageSPIRV(stage_index);

        if (code.size() > 0) {
            spirv::StatelessData stateless_data{};
            auto spirv_module = vvl::CreateSpirvModuleState(code.size() * sizeof(uint32_t), code.data(), state_data.global_settings,
                                                            &stateless_data);

            if (stateless_data.has_group_decoration) {
                // Run optimizer to flatten group decorations
                spv_target_env spirv_environment = PickSpirvEnv(state_data.api_version, true);
                spvtools::Optimizer optimizer(spirv_environment);
                optimizer.RegisterPass(spvtools::CreateFlattenDecorationPass());
                std::vector<uint32_t> optimized_binary;
                auto result = optimizer.Run(spirv_module->words_.data(), spirv_module->words_.size(), &optimized_binary,
                                            spvtools::ValidatorOptions(), true);
                if (result) {
                    // Per the changes in upstream logic, we recreate the shader module state from scratch here
                    spirv_module = CreateSpirvModuleState(optimized_binary.size() * sizeof(uint32_t), optimized_binary.data(),
                                                          state_data.global_settings, &stateless_data);
                }
            }

            // We use the SPIR-V module pointer as the internal shader module handle
            auto handle = (VkShaderModule)spirv_module.get();
            auto module_state = std::make_shared<vvl::ShaderModule>(handle, spirv_module);

            // We have to store the original SPIR-V code to use later in the delayed SPIR-V validation
            // First, this would ensure that SPIR-V validation will produce messages with respect to the original SPIR-V code
            // Second, the decoration flattening stage above will produce SPIR-V that will fail validation (SPIR-V Tools bug)
            shader_stages.emplace_back(ShaderStage{std::move(code), std::move(module_state), std::move(stateless_data)});
        } else {
            shader_stages.emplace_back(ShaderStage{});
        }
    }
    return shader_stages;
}

}  // namespace vvl::sc
