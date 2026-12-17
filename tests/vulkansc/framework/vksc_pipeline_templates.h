/*
 * Copyright (c) 2024-2025 The Khronos Group Inc.
 * Copyright (c) 2024-2025 RasterGrid Kft.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 */
#pragma once

[[maybe_unused]] static char const kSampleComputePipelineJson[] = R"json(
    {
        "ComputePipelineState": {
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "ComputePipeline": {
                "sType": "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stage": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "stage": "VK_SHADER_STAGE_COMPUTE_BIT",
                    "module": "",
                    "pName": "main",
                    "pSpecializationInfo": "NULL"
                },
                "layout": "",
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_COMPUTE_BIT",
                    "filename" : "compute.spv"
                }
            ]
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils"
        ]
    }
)json";

[[maybe_unused]] static char const kSampleComputePipelineJsonWithFeatures[] = R"json(
    {
        "ComputePipelineState": {
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "ComputePipeline": {
                "sType": "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stage": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "stage": "VK_SHADER_STAGE_COMPUTE_BIT",
                    "module": "",
                    "pName": "main",
                    "pSpecializationInfo": "NULL"
                },
                "layout": "",
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_COMPUTE_BIT",
                    "filename" : "compute.spv"
                }
            ],
            "PhysicalDeviceFeatures" : 
            {
                "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2",
                "pNext":
                {
                    "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES",
                    "pNext" : 
                    {
                        "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_SC_1_0_FEATURES",
                        "pNext" : "NULL",
                        "shaderAtomicInstructions": "VK_TRUE"
                    },
                    "samplerMirrorClampToEdge" : "VK_FALSE",
                    "drawIndirectCount" : "VK_FALSE",
                    "storageBuffer8BitAccess" : "VK_FALSE",
                    "uniformAndStorageBuffer8BitAccess" : "VK_FALSE",
                    "storagePushConstant8" : "VK_FALSE",
                    "shaderBufferInt64Atomics" : "VK_FALSE",
                    "shaderSharedInt64Atomics" : "VK_FALSE",
                    "shaderFloat16" : "VK_FALSE",
                    "shaderInt8" : "VK_FALSE",
                    "descriptorIndexing" : "VK_FALSE",
                    "shaderInputAttachmentArrayDynamicIndexing" : "VK_FALSE",
                    "shaderUniformTexelBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageTexelBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderUniformBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderSampledImageArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageImageArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderInputAttachmentArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderUniformTexelBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageTexelBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "descriptorBindingUniformBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingSampledImageUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageImageUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingUniformTexelBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageTexelBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingUpdateUnusedWhilePending" : "VK_FALSE",
                    "descriptorBindingPartiallyBound" : "VK_FALSE",
                    "descriptorBindingVariableDescriptorCount" : "VK_FALSE",
                    "runtimeDescriptorArray" : "VK_FALSE",
                    "samplerFilterMinmax" : "VK_FALSE",
                    "scalarBlockLayout" : "VK_FALSE",
                    "imagelessFramebuffer" : "VK_FALSE",
                    "uniformBufferStandardLayout" : "VK_FALSE",
                    "shaderSubgroupExtendedTypes" : "VK_FALSE",
                    "separateDepthStencilLayouts" : "VK_FALSE",
                    "hostQueryReset" : "VK_FALSE",
                    "timelineSemaphore" : "VK_TRUE",
                    "bufferDeviceAddress" : "VK_FALSE",
                    "bufferDeviceAddressCaptureReplay" : "VK_FALSE",
                    "bufferDeviceAddressMultiDevice" : "VK_FALSE",
                    "vulkanMemoryModel" : "VK_FALSE",
                    "vulkanMemoryModelDeviceScope" : "VK_FALSE",
                    "vulkanMemoryModelAvailabilityVisibilityChains" : "VK_FALSE",
                    "shaderOutputViewportIndex" : "VK_FALSE",
                    "shaderOutputLayer" : "VK_FALSE",
                    "subgroupBroadcastDynamicId" : "VK_FALSE"
                },
                "features": 
                {
                    "robustBufferAccess" : "VK_FALSE",
                    "fullDrawIndexUint32" : "VK_FALSE",
                    "imageCubeArray" : "VK_FALSE",
                    "independentBlend" : "VK_FALSE",
                    "geometryShader" : "VK_FALSE",
                    "tessellationShader" : "VK_FALSE",
                    "sampleRateShading" : "VK_FALSE",
                    "dualSrcBlend" : "VK_FALSE",
                    "logicOp" : "VK_FALSE",
                    "multiDrawIndirect" : "VK_FALSE",
                    "drawIndirectFirstInstance" : "VK_FALSE",
                    "depthClamp" : "VK_FALSE",
                    "depthBiasClamp" : "VK_FALSE",
                    "fillModeNonSolid" : "VK_FALSE",
                    "depthBounds" : "VK_FALSE",
                    "wideLines" : "VK_FALSE",
                    "largePoints" : "VK_FALSE",
                    "alphaToOne" : "VK_FALSE",
                    "multiViewport" : "VK_FALSE",
                    "samplerAnisotropy" : "VK_FALSE",
                    "textureCompressionETC2" : "VK_FALSE",
                    "textureCompressionASTC_LDR" : "VK_FALSE",
                    "textureCompressionBC" : "VK_FALSE",
                    "occlusionQueryPrecise" : "VK_FALSE",
                    "pipelineStatisticsQuery" : "VK_FALSE",
                    "vertexPipelineStoresAndAtomics" : "VK_FALSE",
                    "fragmentStoresAndAtomics" : "VK_FALSE",
                    "shaderTessellationAndGeometryPointSize" : "VK_FALSE",
                    "shaderImageGatherExtended" : "VK_FALSE",
                    "shaderStorageImageExtendedFormats" : "VK_FALSE",
                    "shaderStorageImageMultisample" : "VK_FALSE",
                    "shaderStorageImageReadWithoutFormat" : "VK_FALSE",
                    "shaderStorageImageWriteWithoutFormat" : "VK_FALSE",
                    "shaderUniformBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderSampledImageArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageImageArrayDynamicIndexing" : "VK_FALSE",
                    "shaderClipDistance" : "VK_FALSE",
                    "shaderCullDistance" : "VK_FALSE",
                    "shaderFloat64" : "VK_FALSE",
                    "shaderInt64" : "VK_FALSE",
                    "shaderInt16" : "VK_FALSE",
                    "shaderResourceResidency" : "VK_FALSE",
                    "shaderResourceMinLod" : "VK_FALSE",
                    "sparseBinding" : "VK_FALSE",
                    "sparseResidencyBuffer" : "VK_FALSE",
                    "sparseResidencyImage2D" : "VK_FALSE",
                    "sparseResidencyImage3D" : "VK_FALSE",
                    "sparseResidency2Samples" : "VK_FALSE",
                    "sparseResidency4Samples" : "VK_FALSE",
                    "sparseResidency8Samples" : "VK_FALSE",
                    "sparseResidency16Samples" : "VK_FALSE",
                    "sparseResidencyAliased" : "VK_FALSE",
                    "variableMultisampleRate" : "VK_FALSE",
                    "inheritedQueries" : "VK_FALSE"
                }        
            } 
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils",
            "VK_KHR_synchronization2"
        ]
    }
)json";

[[maybe_unused]] static char const kSampleGraphicsPipelineJson[] = R"json(
    {
        "GraphicsPipelineState": {
            "Renderpass": {
                "sType": "VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO",
                "pNext":"NULL",
                "flags": "0",
                "attachmentCount": 0,
                "pAttachments": [],
                "subpassCount": 1,
                "pSubpasses": [
                    {
                        "flags": "0",
                        "pipelineBindPoint": "VK_PIPELINE_BIND_POINT_GRAPHICS",
                        "inputAttachmentCount": 0,
                        "pInputAttachments": "NULL",
                        "colorAttachmentCount" : 0,
                        "pColorAttachments": "NULL",
                        "pResolveAttachments": "NULL",
                        "pDepthStencilAttachment": "NULL",
                        "preserveAttachmentCount": 0,
                        "pPreserveAttachments": "NULL"
                    }
                ],
                "dependencyCount": 0,
                "pDependencies": "NULL"
            },
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "GraphicsPipeline": {
                "sType": "VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stageCount": 2,
                "pStages": [
                    {
                        "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                        "pNext": "NULL",
                        "flags": "0",
                        "stage": "VK_SHADER_STAGE_VERTEX_BIT",
                        "module": "",
                        "pName": "main",
                        "pSpecializationInfo": "NULL"
                    },
                    {
                        "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                        "pNext": "NULL",
                        "flags": "0",
                        "stage": "VK_SHADER_STAGE_FRAGMENT_BIT",
                        "module": "",
                        "pName": "main",
                        "pSpecializationInfo": "NULL"
                    }
                ],
                "pVertexInputState": 
                {
                    "sType" : "VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO",
                    "pNext":"NULL",
                    "flags" : 0,
                    "vertexBindingDescriptionCount" : 1,
                    "pVertexBindingDescriptions": 
                    [
                    {
                        "binding" : 0,
                        "stride" : 16,
                        "inputRate" : "VK_VERTEX_INPUT_RATE_VERTEX"
                    }
                    ],
                    "vertexAttributeDescriptionCount" : 1,
                    "pVertexAttributeDescriptions": 
                    [
                    {
                        "location" : 0,
                        "binding" : 0,
                        "format" : "VK_FORMAT_R32G32B32A32_SFLOAT",
                        "offset" : 0
                    }
                    ]
                },
                "pInputAssemblyState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "topology": "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST",
                    "primitiveRestartEnable": "VK_FALSE"
                },
                "pTessellationState": "NULL",
                "pViewportState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "viewportCount": 1,
                    "pViewports": "NULL",
                    "scissorCount": 1,
                    "pScissors": "NULL"
                },
                "pRasterizationState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO",
                    "pNext":"NULL",
                    "flags": 0,
                    "depthClampEnable": "VK_FALSE",
                    "rasterizerDiscardEnable": "VK_FALSE",
                    "polygonMode": "VK_POLYGON_MODE_FILL",
                    "cullMode": "0",
                    "frontFace": "VK_FRONT_FACE_COUNTER_CLOCKWISE",
                    "depthBiasEnable": "VK_FALSE",
                    "depthBiasConstantFactor" : 0,
                    "depthBiasClamp": 0,
                    "depthBiasSlopeFactor" : 0,
                    "lineWidth": 1
                },
                "pMultisampleState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "rasterizationSamples": "VK_SAMPLE_COUNT_1_BIT",
                    "sampleShadingEnable": "VK_FALSE",
                    "minSampleShading": 0,
                    "pSampleMask": "NULL",
                    "alphaToCoverageEnable": "VK_FALSE",
                    "alphaToOneEnable": "VK_FALSE"
                },
                "pDepthStencilState": "NULL",
                "pColorBlendState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "logicOpEnable": "VK_FALSE",
                    "logicOp": "VK_LOGIC_OP_CLEAR",
                    "attachmentCount": 0,
                    "pAttachments": "NULL",
                    "blendConstants": [ 0, 0, 0, 0 ]
                },
                "pDynamicState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "dynamicStateCount": 2,
                    "pDynamicStates": [
                        "VK_DYNAMIC_STATE_VIEWPORT",
                        "VK_DYNAMIC_STATE_SCISSOR"
                    ]
                },
                "layout": "",
                "renderPass": "12",
                "subpass": 0,
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_VERTEX_BIT",
                    "filename" : "vertex.spv"
                },
                {
                    "stage" : "VK_SHADER_STAGE_FRAGMENT_BIT",
                    "filename" : "fragment.spv"
                }
            ]
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils"
        ]
    }
)json";

[[maybe_unused]] static char const kSampleGraphicsPipelineJsonWithFeatures[] = R"json(
    {
        "GraphicsPipelineState": {
            "Renderpass": {
                "sType": "VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO",
                "pNext":"NULL",
                "flags": "0",
                "attachmentCount": 0,
                "pAttachments": [],
                "subpassCount": 1,
                "pSubpasses": [
                    {
                        "flags": "0",
                        "pipelineBindPoint": "VK_PIPELINE_BIND_POINT_GRAPHICS",
                        "inputAttachmentCount": 0,
                        "pInputAttachments": "NULL",
                        "colorAttachmentCount" : 0,
                        "pColorAttachments": "NULL",
                        "pResolveAttachments": "NULL",
                        "pDepthStencilAttachment": "NULL",
                        "preserveAttachmentCount": 0,
                        "pPreserveAttachments": "NULL"
                    }
                ],
                "dependencyCount": 0,
                "pDependencies": "NULL"
            },
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "GraphicsPipeline": {
                "sType": "VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stageCount": 2,
                "pStages": [
                    {
                        "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                        "pNext": "NULL",
                        "flags": "0",
                        "stage": "VK_SHADER_STAGE_VERTEX_BIT",
                        "module": "",
                        "pName": "main",
                        "pSpecializationInfo": "NULL"
                    },
                    {
                        "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                        "pNext": "NULL",
                        "flags": "0",
                        "stage": "VK_SHADER_STAGE_FRAGMENT_BIT",
                        "module": "",
                        "pName": "main",
                        "pSpecializationInfo": "NULL"
                    }
                ],
                "pVertexInputState":
                {
                    "sType" : "VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO",
                    "pNext":"NULL",
                    "flags" : 0,
                    "vertexBindingDescriptionCount" : 0,
                    "pVertexBindingDescriptions": 
                    [
                    {
                        "binding" : 0,
                        "stride" : 16,
                        "inputRate" : "VK_VERTEX_INPUT_RATE_VERTEX"
                    }
                    ],
                    "vertexAttributeDescriptionCount" : 0,
                    "pVertexAttributeDescriptions": 
                    [
                    {
                        "location" : 0,
                        "binding" : 0,
                        "format" : "VK_FORMAT_R32G32B32A32_SFLOAT",
                        "offset" : 0
                    }
                    ]
                },
                "pInputAssemblyState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "topology": "VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST",
                    "primitiveRestartEnable": "VK_FALSE"
                },
                "pTessellationState": "NULL",
                "pViewportState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "viewportCount": 1,
                    "pViewports": "NULL",
                    "scissorCount": 1,
                    "pScissors": "NULL"
                },
                "pRasterizationState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO",
                    "pNext":"NULL",
                    "flags": 0,
                    "depthClampEnable": "VK_FALSE",
                    "rasterizerDiscardEnable": "VK_FALSE",
                    "polygonMode": "VK_POLYGON_MODE_FILL",
                    "cullMode": "0",
                    "frontFace": "VK_FRONT_FACE_COUNTER_CLOCKWISE",
                    "depthBiasEnable": "VK_FALSE",
                    "depthBiasConstantFactor" : 0,
                    "depthBiasClamp": 0,
                    "depthBiasSlopeFactor" : 0,
                    "lineWidth": 1
                },
                "pMultisampleState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": 0,
                    "rasterizationSamples": "VK_SAMPLE_COUNT_1_BIT",
                    "sampleShadingEnable": "VK_FALSE",
                    "minSampleShading": 0,
                    "pSampleMask": "NULL",
                    "alphaToCoverageEnable": "VK_FALSE",
                    "alphaToOneEnable": "VK_FALSE"
                },
                "pDepthStencilState": "NULL",
                "pColorBlendState": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "logicOpEnable": "VK_FALSE",
                    "logicOp": "VK_LOGIC_OP_CLEAR",
                    "attachmentCount": 1,
                    "pAttachments": "NULL",
                    "blendConstants": [ 0, 0, 0, 0 ]
                },
                "pDynamicState": "NULL",
                "layout": "",
                "renderPass": "12",
                "subpass": 0,
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_VERTEX_BIT",
                    "filename" : "vertex.spv"
                },
                {
                    "stage" : "VK_SHADER_STAGE_FRAGMENT_BIT",
                    "filename" : "fragment.spv"
                }
            ],
            "PhysicalDeviceFeatures" : 
            {
                "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2",
                "pNext":
                {
                    "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES",
                    "pNext" : 
                    {
                        "sType" : "VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_SC_1_0_FEATURES",
                        "pNext" : "NULL",
                        "shaderAtomicInstructions": "VK_TRUE"
                    },
                    "samplerMirrorClampToEdge" : "VK_FALSE",
                    "drawIndirectCount" : "VK_FALSE",
                    "storageBuffer8BitAccess" : "VK_FALSE",
                    "uniformAndStorageBuffer8BitAccess" : "VK_FALSE",
                    "storagePushConstant8" : "VK_FALSE",
                    "shaderBufferInt64Atomics" : "VK_FALSE",
                    "shaderSharedInt64Atomics" : "VK_FALSE",
                    "shaderFloat16" : "VK_FALSE",
                    "shaderInt8" : "VK_FALSE",
                    "descriptorIndexing" : "VK_FALSE",
                    "shaderInputAttachmentArrayDynamicIndexing" : "VK_FALSE",
                    "shaderUniformTexelBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageTexelBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderUniformBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderSampledImageArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageImageArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderInputAttachmentArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderUniformTexelBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "shaderStorageTexelBufferArrayNonUniformIndexing" : "VK_FALSE",
                    "descriptorBindingUniformBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingSampledImageUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageImageUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingUniformTexelBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingStorageTexelBufferUpdateAfterBind" : "VK_FALSE",
                    "descriptorBindingUpdateUnusedWhilePending" : "VK_FALSE",
                    "descriptorBindingPartiallyBound" : "VK_FALSE",
                    "descriptorBindingVariableDescriptorCount" : "VK_FALSE",
                    "runtimeDescriptorArray" : "VK_FALSE",
                    "samplerFilterMinmax" : "VK_FALSE",
                    "scalarBlockLayout" : "VK_FALSE",
                    "imagelessFramebuffer" : "VK_FALSE",
                    "uniformBufferStandardLayout" : "VK_FALSE",
                    "shaderSubgroupExtendedTypes" : "VK_FALSE",
                    "separateDepthStencilLayouts" : "VK_FALSE",
                    "hostQueryReset" : "VK_FALSE",
                    "timelineSemaphore" : "VK_TRUE",
                    "bufferDeviceAddress" : "VK_FALSE",
                    "bufferDeviceAddressCaptureReplay" : "VK_FALSE",
                    "bufferDeviceAddressMultiDevice" : "VK_FALSE",
                    "vulkanMemoryModel" : "VK_FALSE",
                    "vulkanMemoryModelDeviceScope" : "VK_FALSE",
                    "vulkanMemoryModelAvailabilityVisibilityChains" : "VK_FALSE",
                    "shaderOutputViewportIndex" : "VK_FALSE",
                    "shaderOutputLayer" : "VK_FALSE",
                    "subgroupBroadcastDynamicId" : "VK_FALSE"
                },
                "features": 
                {
                    "robustBufferAccess" : "VK_FALSE",
                    "fullDrawIndexUint32" : "VK_FALSE",
                    "imageCubeArray" : "VK_FALSE",
                    "independentBlend" : "VK_FALSE",
                    "geometryShader" : "VK_FALSE",
                    "tessellationShader" : "VK_FALSE",
                    "sampleRateShading" : "VK_FALSE",
                    "dualSrcBlend" : "VK_FALSE",
                    "logicOp" : "VK_FALSE",
                    "multiDrawIndirect" : "VK_FALSE",
                    "drawIndirectFirstInstance" : "VK_FALSE",
                    "depthClamp" : "VK_FALSE",
                    "depthBiasClamp" : "VK_FALSE",
                    "fillModeNonSolid" : "VK_FALSE",
                    "depthBounds" : "VK_FALSE",
                    "wideLines" : "VK_FALSE",
                    "largePoints" : "VK_FALSE",
                    "alphaToOne" : "VK_FALSE",
                    "multiViewport" : "VK_FALSE",
                    "samplerAnisotropy" : "VK_FALSE",
                    "textureCompressionETC2" : "VK_FALSE",
                    "textureCompressionASTC_LDR" : "VK_FALSE",
                    "textureCompressionBC" : "VK_FALSE",
                    "occlusionQueryPrecise" : "VK_FALSE",
                    "pipelineStatisticsQuery" : "VK_FALSE",
                    "vertexPipelineStoresAndAtomics" : "VK_FALSE",
                    "fragmentStoresAndAtomics" : "VK_FALSE",
                    "shaderTessellationAndGeometryPointSize" : "VK_FALSE",
                    "shaderImageGatherExtended" : "VK_FALSE",
                    "shaderStorageImageExtendedFormats" : "VK_FALSE",
                    "shaderStorageImageMultisample" : "VK_FALSE",
                    "shaderStorageImageReadWithoutFormat" : "VK_FALSE",
                    "shaderStorageImageWriteWithoutFormat" : "VK_FALSE",
                    "shaderUniformBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderSampledImageArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageBufferArrayDynamicIndexing" : "VK_FALSE",
                    "shaderStorageImageArrayDynamicIndexing" : "VK_FALSE",
                    "shaderClipDistance" : "VK_FALSE",
                    "shaderCullDistance" : "VK_FALSE",
                    "shaderFloat64" : "VK_FALSE",
                    "shaderInt64" : "VK_FALSE",
                    "shaderInt16" : "VK_FALSE",
                    "shaderResourceResidency" : "VK_FALSE",
                    "shaderResourceMinLod" : "VK_FALSE",
                    "sparseBinding" : "VK_FALSE",
                    "sparseResidencyBuffer" : "VK_FALSE",
                    "sparseResidencyImage2D" : "VK_FALSE",
                    "sparseResidencyImage3D" : "VK_FALSE",
                    "sparseResidency2Samples" : "VK_FALSE",
                    "sparseResidency4Samples" : "VK_FALSE",
                    "sparseResidency8Samples" : "VK_FALSE",
                    "sparseResidency16Samples" : "VK_FALSE",
                    "sparseResidencyAliased" : "VK_FALSE",
                    "variableMultisampleRate" : "VK_FALSE",
                    "inheritedQueries" : "VK_FALSE"
                }        
            }
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils",
            "VK_KHR_synchronization2"
        ]
    }
)json";

[[maybe_unused]] static char const kSampleComputePipelineWithSpecializationConstantJson[] = R"json(
    {
        "ComputePipelineState": {
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "ComputePipeline": {
                "sType": "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stage": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "stage": "VK_SHADER_STAGE_COMPUTE_BIT",
                    "module": "",
                    "pName": "main",
                    "pSpecializationInfo": {
                        "mapEntryCount": 1,
                        "pMapEntries": [
                            {
                                "constantID": 0,
                                "offset": 0,
                                "size": 4
                            }
                        ],
                        "dataSize": 4,
                        "pData": [ 0, 0, 0, 0 ]
                    }
                },
                "layout": "",
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_COMPUTE_BIT",
                    "filename" : "compute.spv"
                }
            ]
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils"
        ]
    }
)json";

[[maybe_unused]] static char const kSampleComputePipelineWithBase64SpecializationConstantJson[] = R"json(
    {
        "ComputePipelineState": {
            "YcbcrSamplers": [],
            "ImmutableSamplers": [],
            "DescriptorSetLayouts": [],
            "PipelineLayout": {
                "sType": "VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO",
                "pNext": "NULL",
                "flags": 0,
                "setLayoutCount": 0,
                "pSetLayouts": "NULL",
                "pushConstantRangeCount": 0,
                "pPushConstantRanges": "NULL"
            },
            "ComputePipeline": {
                "sType": "VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO",
                "pNext": "NULL",
                "flags": "0",
                "stage": {
                    "sType": "VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO",
                    "pNext": "NULL",
                    "flags": "0",
                    "stage": "VK_SHADER_STAGE_COMPUTE_BIT",
                    "module": "",
                    "pName": "main",
                    "pSpecializationInfo": {
                        "mapEntryCount": 1,
                        "pMapEntries": [
                            {
                                "constantID": 0,
                                "offset": 0,
                                "size": 4
                            }
                        ],
                        "dataSize": 4,
                        "pData": "AAAAAA=="
                    }
                },
                "layout": "",
                "basePipelineHandle": "",
                "basePipelineIndex": 0
            },
            "ShaderFileNames" :
            [
                {
                    "stage" : "VK_SHADER_STAGE_COMPUTE_BIT",
                    "filename" : "compute.spv"
                }
            ]
        },
        "EnabledExtensions" :
        [
            "VK_EXT_debug_utils"
        ]
    }
)json";
