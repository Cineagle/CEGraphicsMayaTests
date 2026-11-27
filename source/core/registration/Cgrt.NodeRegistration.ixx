module;
#include <maya/MPxNode.h>
#include <maya/MTypeId.h>
#include <maya/MString.h>

export module Cgrt.NodeRegistration;
export import std;


export namespace Cgrt
{
    template <typename T>
    concept NodeFullRegister = requires {
        { T::option } -> std::same_as<const std::string_view&>;
        { T::id } -> std::same_as<const MTypeId&>;
        { T::creator() } -> std::same_as<void*>;
        { T::initialize() } -> std::same_as<MStatus>;
        { T::type } -> std::same_as<const MPxNode::Type&>;
        { T::classification } -> std::same_as<const MString&>;
    };


    template <typename T>
    concept NodePartialRegister = requires {
        { T::option } -> std::same_as<const std::string_view&>;
        { T::id } -> std::same_as<const MTypeId&>;
        { T::creator() } -> std::same_as<void*>;
        { T::initialize() } -> std::same_as<MStatus>;
        { T::type } -> std::same_as<const MPxNode::Type&>;
    };


    template <typename T>
    concept NodeUnregister = requires {
        { T::option } -> std::same_as<const std::string_view&>;
        { T::id } -> std::same_as<const MTypeId&>;
    };


    template <typename T>
    concept MPxNodeBased = std::is_base_of_v<MPxNode, std::remove_cvref_t<T>>;


    template <typename T, typename P = MFnPlugin>
    class NodeRegistration {
    public:
        static std::pair<std::string_view, MStatus> registerOption(P& pluginFn)
            requires MPxNodeBased<T>;
        static std::pair<std::string_view, MStatus> unregisterOption(P& pluginFn)
            requires MPxNodeBased<T>;
    };
}

namespace Cgrt
{
    template <typename T, typename P>
    std::pair<std::string_view, MStatus> NodeRegistration<T, P>::registerOption(
        P& pluginFn) requires MPxNodeBased<T>
    {
        if constexpr (NodeFullRegister<T>) {
            return {
                T::option,
                pluginFn.registerNode(
                    T::option.data(),
                    T::id,
                    T::creator,
                    T::initialize,
                    T::type,
                    &T::classification
                )
            };
        }
        else if constexpr (NodePartialRegister<T>) {
            return {
                T::option,
                pluginFn.registerNode(
                    T::option.data(),
                    T::id,
                    T::creator,
                    T::initialize,
                    T::type
                )
            };
        }

        return { "Unknown", MStatus::kFailure };
    }
    
    template <typename T, typename P>
    std::pair<std::string_view, MStatus> NodeRegistration<T, P>::unregisterOption(
        P& pluginFn) requires MPxNodeBased<T>
    {
        if constexpr (NodeUnregister<T>) {
            return {
                T::option,
                pluginFn.deregisterNode(
                    T::id
                )
            };
        }

        return { "Unknown", MStatus::kFailure };
    }
}