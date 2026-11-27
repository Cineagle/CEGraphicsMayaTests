module;
#include "Cgrt.StatusCheck.h"
#include <maya/MPxCommand.h>
#include <maya/MSyntax.h>
#include <maya/MPxNode.h>
#include <maya/MTypeId.h>
#include <maya/MString.h>
#include <maya/MGlobal.h>
#include <maya/MTime.h>
#include <maya/MAnimControl.h>
#include <maya/MAnimUtil.h>
#include <maya/MFnAnimCurve.h>
#include <maya/MFnDependencyNode.h>
#include <maya/MObject.h>
#include <maya/MObjectArray.h>
#include <maya/MPlug.h>
#include <maya/MPlugArray.h>
#include <maya/MItCurveCV.h>
#include <maya/MItSurfaceCV.h>
#include <maya/MItMeshVertex.h>
#include <maya/MArgDatabase.h>
#include <maya/MEulerRotation.h>
#include <maya/MPoint.h>
#include <maya/MQuaternion.h>
#include <maya/MTransformationMatrix.h>
#include <maya/MDagPath.h>
#include <maya/MFnSet.h>
#include <maya/MDagModifier.h>
#include <maya/MDataHandle.h>

#include <windows.h>

export module Cgrt.Utils;
export import std;


export namespace Cgrt
{
    template <typename T, typename U>
    concept ForwardedAs =
        std::same_as<std::remove_cvref_t<T>, U>;


    template <typename T>
    concept VertexIteratorLike =
        std::same_as<std::remove_cvref_t<T>, MItCurveCV> ||
        std::same_as<std::remove_cvref_t<T>, MItSurfaceCV> ||
        std::same_as<std::remove_cvref_t<T>, MItMeshVertex>;


    template<typename T>
    concept FlagArgumentLike =
        requires(const MArgDatabase& argData, T& value) {
        { argData.getFlagArgument("", 0, value) } -> std::same_as<MStatus>;
    };


    template<typename M, typename... Args>
        concept SetPlugValueLike = std::is_invocable_r_v<MStatus, M, MPlug&, Args...>;


    enum class AnimCurveType { t, r, s, tr, ts, trs, rs };
    enum class AnimHighlightState { Invisible, Visible };


    class AnimTime {
    public:
        MTime begin{};
        MTime end{};
    };


    class MeasureExecution {
    public:
        MeasureExecution(const std::string_view option);
        ~MeasureExecution();
    public:
        static std::unique_ptr<MeasureExecution> create(const std::string_view option,
           const bool mustShowExeSpeed);
    private:
        void startMeasure()& noexcept;
        double stopMeasure() const&;
    private:
        MString option_;
        inline static std::chrono::steady_clock::time_point startTime_{};
    };


    class SuspendViewport {
    public:
        SuspendViewport();
        ~SuspendViewport();
    public:
        static std::unique_ptr<SuspendViewport> create();
    private:
        void suspend() const&;
        void resume() const&;
    public:
        static constexpr std::string_view option{ "suspendViewport" };
    private:
        inline static MStringArray evaluatioтMode_;
    };


    class MDataHandleGuard {
    public:
        MDataHandleGuard(MPlug& plug, MDataHandle& handle);
        ~MDataHandleGuard();
    private:
        MPlug& plug_;
        MDataHandle& handle_;
    };
    

    class Utils {
    public:
        static void displayInfo(const std::string_view option, const std::string_view info);
        static void displayWarning(const std::string_view option, const std::string_view info);
        
        static void displayError(
            const std::string_view option, 
            const MStatus st,
            const std::source_location location = std::source_location::current());
        
        static void displayError(
            const std::string_view option, 
            const std::string_view info, 
            const MStatus st,
            const std::source_location location = std::source_location::current());

        static void displayError(
            const std::string_view option, 
            const std::string_view info,
            const std::source_location location = std::source_location::current());

        static bool checkError(
            const std::string_view option, 
            const MStatus st,
            const std::source_location location = std::source_location::current());

        static bool checkError(
            const std::string_view option, 
            const std::string_view info, 
            const MStatus st,
            const std::source_location location = std::source_location::current());

        static AnimHighlightState animHighlightState(MStatus& st);
        static AnimTime animHighlightTime(MStatus& st);
        static AnimTime animPlaybackTime();
        static AnimTime animAbsoluteTime();

        static std::vector<std::unique_ptr<MFnAnimCurve>> animCurves(
            const MObject& node,
            AnimCurveType curveType, 
            MStatus& st);

        static std::vector<std::unique_ptr<MFnAnimCurve>> animCurves(
            const MObject& node,
            const std::vector<MString>& attr, 
            MStatus& st);

        static MStatus addCurve(
            std::vector<std::unique_ptr<MFnAnimCurve>>& curves,
            const MObject& node);

        static AnimTime animCurvesTime(
            const MObject& object, 
            AnimCurveType curveType, 
            MStatus& st);

        static AnimTime animCurvesTime(
            const std::vector<std::unique_ptr<MFnAnimCurve>>& curves, 
            MStatus& st);

        static MStatus flagValue(
            const MArgDatabase& argData, 
            const unsigned int index, 
            FlagArgumentLike auto& value, 
            const std::string_view flag);

        static double withinPIRange(const double value);
        static MStatus highlightTimeSlider(const MTime& begin, const MTime& end);

        static MString replaceNamespaceCharacter(const MString& name);

        static MEulerRotation eulerRotationByPoints(
            const MPoint& last,
            const MPoint& prev, 
            MStatus& st, 
            const MEulerRotation::RotationOrder order = MEulerRotation::kXYZ);

        static HMODULE moduleHandle();

        template <typename M, typename... Args>
            requires SetPlugValueLike<M, Args...>
        static MStatus setPlugValue(
            const MString& attrName, 
            const MFnDependencyNode& depFn, 
            M method, 
            Args&&... args);

        static MEulerRotation::RotationOrder convertOrder(
            const MTransformationMatrix::RotationOrder order) noexcept;

        static MString rootName(const MDagPath& path, MStatus& st);
        static MStatus disableTRS(const MObject& node);

        static MStatus addTransformToSet(
            const MFnSet& setFn, 
            const MObject& node,
            const std::unique_ptr<MDagModifier>& modifier);

        static MStatus addSetToSet(
            const MFnSet& setFn,
            const MObject& node,
            const std::unique_ptr<MDagModifier>& modifier);

        static MStatus skipAddAttr(
            const MFnDependencyNode& depFn,
            const std::string_view findAttr,
            const std::string_view skipAttr,
            MString& skip);
    private:
        static std::string formLocation(const std::source_location location);
    public:
        static constexpr std::string_view option{ "utils" };
        static constexpr unsigned int registrationPrefix{ 0x6A91D3 };
        inline static const std::vector<MString> t_attr{ "tx", "ty", "tz" };
        inline static const std::vector<MString> r_attr{ "rx", "ry", "rz" };
        inline static const std::vector<MString> s_attr{ "sx", "sy", "sz" };
        inline static const std::vector<MString> tr_attr{ "tx", "ty", "tz", "rx", "ry", "rz" };
        inline static const std::vector<MString> ts_attr{ "tx", "ty", "tz", "sx", "sy", "sz" };
        inline static const std::vector<MString> trs_attr{ "tx", "ty", "tz", "rx", "ry", "rz", "sx", "sy", "sz" };
        inline static const std::vector<MString> rs_attr{ "rx", "ry", "rz", "sx", "sy", "sz" };
    };
}

namespace Cgrt
{
    MeasureExecution::MeasureExecution(const std::string_view option) :
        option_{ option.data() }
    {
        startMeasure();
    }

    MeasureExecution::~MeasureExecution() {
        try {
            const auto duration = stopMeasure();
            MGlobal::displayInfo("Option \"" + option_ + "\" - execution time: " + duration);
        }
        catch (...){}
    }

    std::unique_ptr<MeasureExecution> MeasureExecution::create(
        const std::string_view option, const bool mustShowExeSpeed) 
    {
        return mustShowExeSpeed ? std::make_unique<MeasureExecution>(option) : nullptr;
    }

    void MeasureExecution::startMeasure()& noexcept {
        startTime_ = std::chrono::steady_clock::now();
    }

    double MeasureExecution::stopMeasure() const& {
        const auto endTime = std::chrono::steady_clock::now();
        const std::chrono::duration<double> elapsed{ endTime - startTime_ };
        return elapsed.count();
    }
}

namespace Cgrt
{
    SuspendViewport::SuspendViewport() {
        suspend();
    }

    SuspendViewport::~SuspendViewport() {
        resume();
    }

    std::unique_ptr<SuspendViewport> SuspendViewport::create() {
        return std::make_unique<SuspendViewport>();
    }

    void SuspendViewport::suspend() const& {
        checkv(MGlobal::executeCommand("evaluationManager -q -mode;", evaluatioтMode_));
        checkv(MGlobal::executeCommand("refresh -suspend true;"));
        checkv(MGlobal::executeCommand("evaluationManager -mode \"off\";"));
    }

    void SuspendViewport::resume() const& {
        checkv(MGlobal::executeCommand("refresh -suspend false;"));
        checkv(MGlobal::executeCommand("evaluationManager -mode \"" + evaluatioтMode_[0] + "\";"));
    }
}

namespace Cgrt
{
    MDataHandleGuard::MDataHandleGuard(MPlug& plug, MDataHandle& handle) :
        plug_{ plug },
        handle_{ handle }
    {}

    MDataHandleGuard::~MDataHandleGuard() {
        plug_.destructHandle(handle_);
    }
}

namespace Cgrt
{
    void Utils::displayInfo(const std::string_view option, const std::string_view info) {
        MGlobal::displayInfo(
            std::format(
                "Option \"{}\" - {}",
                option,
                info
            ).c_str()
        );
    }

    void Utils::displayWarning(const std::string_view option, const std::string_view info) {
        MGlobal::displayWarning(
            std::format(
                "Option \"{}\" - {}",
                option,
                info
            ).c_str()
        );
    }

    void Utils::displayError(
        const std::string_view option,
        const MStatus st,
        const std::source_location location)
    {
        MGlobal::displayError(
            std::format(
                "Option \"{}\" failed."
                " Status: {}. Location: {}",
                option,
                st.errorString().asChar(),
                formLocation(location)
            ).c_str()
        );
    }

    void Utils::displayError(
        const std::string_view option,
        const std::string_view info,
        const std::source_location location)
    {
        MGlobal::displayError(
            std::format(
                "Option \"{}\" failed.{}"
                " Location: {}",
                option, 
                info.empty() ? "" : std::format(" {}", info),
                formLocation(location)
            ).c_str()
        );
    }

    void Utils::displayError(
        const std::string_view option,
        const std::string_view info,
        const MStatus st,
        const std::source_location location)
    {
        MGlobal::displayError(
            std::format(
                "Option \"{}\" failed.{}"
                " Status: {}. Location: {}",
                option,
                info.empty() ? "" : std::format(" {}", info),
                st.errorString().asChar(),
                formLocation(location)
            ).c_str()
        );
    }

    bool Utils::checkError(
        const std::string_view option,
        const MStatus st,
        const std::source_location location)
    {
        if (!st) [[unlikely]] {
            Utils::displayError(option, st, location);
            return true;
        }
        return false;
    }

    bool Utils::checkError(
        const std::string_view option,
        const std::string_view info,
        const MStatus st, const std::source_location location)
    {
        if (!st) [[unlikely]] {
            Utils::displayError(option, info, st, location);
            return true;
        }
        return false;
    }

    AnimHighlightState Utils::animHighlightState(MStatus& st) {
        int highlighted{};
        st = MGlobal::executeCommand("timeControl -q -rangeVisible $gPlayBackSlider;",
            highlighted);

        checkv(st);

        return highlighted ? AnimHighlightState::Visible : AnimHighlightState::Invisible;
    }

    AnimTime Utils::animHighlightTime(MStatus& st) {
        MDoubleArray range;

        st = MGlobal::executeCommand("timeControl -q -rangeArray $gPlayBackSlider;", range);
        checkrdef(st);

        AnimTime animTime{
            .begin{ MTime{ range[0], MTime::uiUnit() } },
            .end{ MTime{ range[1], MTime::uiUnit() } }
        };

        --animTime.end;

        return animTime;
    }

    AnimTime Utils::animPlaybackTime() {
        return {
            .begin{ MAnimControl::minTime() },
            .end{ MAnimControl::maxTime() }
        };
    }

    AnimTime Utils::animAbsoluteTime() {
        return {
            .begin{ MAnimControl::animationStartTime() },
            .end{ MAnimControl::animationEndTime() }
        };
    }

    std::vector<std::unique_ptr<MFnAnimCurve>> Utils::animCurves(
        const MObject& node,
        AnimCurveType curveType,
        MStatus& st)
    {
        switch (curveType) {
        case AnimCurveType::t: 
            return animCurves(node, t_attr, st);
        case AnimCurveType::r:
            return animCurves(node, r_attr, st);
        case AnimCurveType::s: 
            return animCurves(node, s_attr, st);
        case AnimCurveType::tr: 
            return animCurves(node, tr_attr, st);
        case AnimCurveType::ts: 
            return animCurves(node, ts_attr, st);
        case AnimCurveType::trs: 
            return animCurves(node, trs_attr, st);
        case AnimCurveType::rs:
            return animCurves(node, rs_attr, st);
        }

        return {};
    }

    std::vector<std::unique_ptr<MFnAnimCurve>>  Utils::animCurves(
        const MObject& node,
        const std::vector<MString>& attr,
        MStatus& st)
    {
        const MFnDependencyNode depFn{ node, &st };
        checkrdef(st);

        std::vector<std::unique_ptr<MFnAnimCurve>> curves;

        for (const auto& name : attr) {
            MStatus found;
            const auto attrPlug = depFn.findPlug(name, false, &found);
            if (!found) {
                displayWarning("`Utils::animCurves`", "findPlug failed."
                    " Function set does not have a valid object, or the plug could not be found.");
                continue;
            }

            MObjectArray layers;
            MPlugArray plugs;
            MAnimUtil::findAnimationLayers(attrPlug, layers, plugs, &st);
            checkrdef(st);

            if (plugs.length()) {
                for (const auto& plug : plugs) {
                    auto isNull = plug.isNull(&st);
                    checkrdef(st);

                    if (isNull) {
                        continue;
                    }

                    const auto source = plug.source(&st);
                    checkrdef(st);

                    isNull = source.isNull(&st);
                    checkrdef(st);

                    if (isNull) {
                        continue;
                    }

                    const auto animCurve = source.node(&st);
                    checkrdef(st);

                    st = addCurve(curves, animCurve);
                    checkrdef(st);
                }
            }
            else {
                MObjectArray animation;
                MAnimUtil::findAnimation(attrPlug, animation, &st);
                checkrdef(st);

                for (const auto& animCurve : animation) {
                    st = addCurve(curves, animCurve);
                    checkrdef(st);
                }
            }
        }

        return curves;
    }

    MStatus Utils::addCurve(
        std::vector<std::unique_ptr<MFnAnimCurve>>& curves,
        const MObject& node)
    {
        MStatus st;

        if (!node.hasFn(MFn::kAnimCurve)) {
            displayWarning(option, "`node` is not a MFn::kAnimCurve.");
            return st;
        }

        auto curve = std::make_unique<MFnAnimCurve>(node, &st);
        checkrst(st);

        curves.push_back(std::move(curve));

        return MStatus::kSuccess;
    }

    AnimTime Utils::animCurvesTime(
        const MObject& object,
        AnimCurveType curveType, 
        MStatus& st)
    {
        const auto curves = animCurves(object, curveType, st);
        checkrdef(st);

        return animCurvesTime(curves, st);
    }

    AnimTime Utils::animCurvesTime(
        const std::vector<std::unique_ptr<MFnAnimCurve>>& curves,
        MStatus& st)
    {
        if (curves.empty()) {
            return {};
        }

        MTime animBegin;
        MTime animEnd;
        bool firstCompare{ true };

        for (const auto& curve : curves) {
            const auto numKeys = curve->numKeys(&st);
            checkrdef(st);

            if (!numKeys) {
                continue;
            }

            const auto begin = curve->time(0, &st);
            checkrdef(st);

            const auto end = curve->time(numKeys - 1, &st);
            checkrdef(st);

            if (firstCompare) {
                firstCompare = false;
                animBegin = begin;
                animEnd = end;
            }
            else {
                if (begin < animBegin) {
                    animBegin = begin;
                }

                if (end > animEnd) {
                    animEnd = end;
                }
            }
        }

        return {
            .begin{ animBegin },
            .end{ animEnd }
        };
    }

    static MStatus Utils::flagValue(
        const MArgDatabase& argData,
        const unsigned int index,
        FlagArgumentLike auto& value,
        const std::string_view flag)
    {
        MStatus st;

        const auto isFlagSet = argData.isFlagSet(flag.data(), &st);
        checkrst(st);

        if (isFlagSet) {
            checkrst(argData.getFlagArgument(flag.data(), index, value));
        }

        return MStatus::kSuccess;
    }

    double Utils::withinPIRange(const double value) {
        const auto pi = std::numbers::pi_v<double>;

        auto newValue = std::fmod(value, 2.0 * pi);

        if (newValue > pi) {
            newValue -= 2.0 * pi;
        }
        else if (newValue < -pi) {
            newValue += 2.0 * pi;
        }

        return newValue;
    }

    MStatus Utils::highlightTimeSlider(const MTime& begin, const MTime& end) {
        MString cmd{ "playbackOptions -selectionStartTime " };
        cmd += begin.value();
        cmd += " -selectionEndTime ";
        cmd += end.value();
        cmd += " -selectionVisible true;";

        checkrst(MGlobal::executeCommandOnIdle(cmd));

        return MStatus::kSuccess;
    }

    MString Utils::replaceNamespaceCharacter(const MString& name) {
        if (!name.length()) {
            return name;
        }
        
        std::string text{ name.asChar() };
        std::ranges::replace_if(text, [](const auto& ch) { 
                return ch == ':'; 
            }, '_'
        );

        return MString{ text.c_str() };
    }

    std::string Utils::formLocation(const std::source_location location) {
#ifndef NDEBUG 
        const std::string file{ std::filesystem::path(location.file_name()).filename().string() };
#else
        const std::string file{ location.file_name() };
#endif
        std::string text;

        text.append("\n\n*Location:*");

        text.append("\n- File: `");
        text.append(file);
        text.push_back('`');

        text.append("\n- Line: ");
        text.append(std::to_string(location.line()));

        text.append("\n- Column: ");
        text.append(std::to_string(location.column()));

        text.append("\n- Function: `");
        text.append(location.function_name());
        text.push_back('`');

        return text;
    }

    MEulerRotation Utils::eulerRotationByPoints(
        const MPoint& last,
        const MPoint& prev,
        MStatus& st,
        const MEulerRotation::RotationOrder order)
    {
        MEulerRotation rotate;
        const auto diff = last - prev;

        const auto isYAxisUp = MGlobal::isYAxisUp(&st);
        checkrdef(st);

        if (isYAxisUp) {
            const auto pitch = withinPIRange(std::atan2(diff.y, 
                std::sqrt(diff.x * diff.x + diff.z * diff.z)));
            const auto yaw = withinPIRange(std::atan2(diff.x, diff.z));
            rotate.setValue(-pitch, yaw, 0.0, order);
        }
        else {
            const auto pitch = withinPIRange(std::atan2(diff.z,
                std::sqrt(diff.x * diff.x + diff.y * diff.y)));
            const auto yaw = withinPIRange(std::atan2(diff.x, diff.y));
            rotate.setValue(pitch, 0.0, -yaw, order);
        }

        return rotate;
    }

    HMODULE Utils::moduleHandle() {
        HMODULE module{};
        GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<const char*>(moduleHandle), &module);
        return module;
    }

    template <typename M, typename... Args>
        requires SetPlugValueLike<M, Args...>
    MStatus Utils::setPlugValue(
        const MString& attrName,
        const MFnDependencyNode& depFn,
        M method,
        Args&&... args)
    {
        MStatus st;

        auto plug = depFn.findPlug(attrName, false, &st);
        checkrst(st);

        st = std::invoke(method, plug, std::forward<Args>(args)...);
        checkrst(st);

        return MStatus::kSuccess;
    }

    MEulerRotation::RotationOrder Utils::convertOrder(
        const MTransformationMatrix::RotationOrder order) noexcept
    {
        switch (order) {
        case MTransformationMatrix::kXYZ:
            return MEulerRotation::kXYZ;
        case MTransformationMatrix::kYZX:
            return MEulerRotation::kYZX;
        case MTransformationMatrix::kZXY:
            return MEulerRotation::kZXY;
        case MTransformationMatrix::kXZY:
            return MEulerRotation::kXZY;
        case MTransformationMatrix::kYXZ:
            return MEulerRotation::kYXZ;
        case MTransformationMatrix::kZYX:
            return MEulerRotation::kZYX;
        }

        return MEulerRotation::kXYZ;
    }

    MString Utils::rootName(const MDagPath& path, MStatus& st) {
        if (!path.isValid()) {
            st = MStatus::kFailure;
            return {};
        }

        MString name;

        const auto pathLength = path.length(&st);
        checkrdef(st);

        if (pathLength > 1) {
            auto currentPath = path;
            checkrdef(currentPath.pop(pathLength - 1));

            const auto pathNode = currentPath.node(&st);
            checkrdef(st);

            const MFnDependencyNode depFn{ pathNode, &st };
            checkrdef(st);

            name = depFn.name(&st);
            checkrdef(st);
        }

        return name;
    }

    MStatus Utils::disableTRS(const MObject& node) {
        MStatus st;

        const MFnDependencyNode depFn{ node, &st };
        checkrst(st);

        for (const auto& name : trs_attr) {
            auto plug = depFn.findPlug(name, false, &st);
            checkrst(st);

            checkrst(plug.setLocked(true));
            checkrst(plug.setKeyable(false));
        }

        return MStatus::kSuccess;
    }

    MStatus Utils::addTransformToSet(
        const MFnSet& setFn,
        const MObject& node,
        const std::unique_ptr<MDagModifier>& modifier) 
    {
        MStatus st;

        const auto isMember = setFn.isMember(node, &st);
        checkrst(st);

        if (isMember) {
            return MStatus::kSuccess;
        }

        const MFnDependencyNode nodeDepFn{ node, &st };
        checkrst(st);

        const auto objGroups = nodeDepFn.findPlug("instObjGroups", false, &st);
        checkrst(st);

        const auto setMembers = setFn.findPlug("dagSetMembers", false, &st);
        checkrst(st);

        unsigned int nextIndex{};

        const auto membersCount = setMembers.numElements(&st);
        checkrst(st);

        if (membersCount > 0) {
            const auto lastActiveElement = setMembers.elementByPhysicalIndex(membersCount - 1, &st);
            checkrst(st);

            const auto lastIndex = lastActiveElement.logicalIndex(&st);
            checkrst(st);

            nextIndex = lastIndex + 1;
        }

        const auto source = objGroups.elementByLogicalIndex(0, &st);
        checkrst(st);

        const auto dest = setMembers.elementByLogicalIndex(nextIndex, &st);
        checkrst(st);

        checkrst(modifier->connect(source, dest));
        checkrst(modifier->doIt());

        return MStatus::kSuccess;
    }

    MStatus Utils::addSetToSet(
        const MFnSet& setFn,
        const MObject& node,
        const std::unique_ptr<MDagModifier>& modifier)
    {
        MStatus st;

        const auto isMember = setFn.isMember(node, &st);
        checkrst(st);

        if (isMember) {
            return MStatus::kSuccess;
        }

        const MFnDependencyNode nodeDepFn{ node, &st };
        checkrst(st);

        const auto message = nodeDepFn.findPlug("message", false, &st);
        checkrst(st);

        const auto setMembers = setFn.findPlug("dnSetMembers", false, &st);
        checkrst(st);

        unsigned int nextIndex{};

        const auto membersCount = setMembers.numElements(&st);
        checkrst(st);

        if (membersCount > 0) {
            const auto lastActiveElement = setMembers.elementByPhysicalIndex(membersCount - 1, &st);
            checkrst(st);

            const auto lastIndex = lastActiveElement.logicalIndex(&st);
            checkrst(st);

            nextIndex = lastIndex + 1;
        }

        const auto dest = setMembers.elementByLogicalIndex(nextIndex, &st);
        checkrst(st);

        checkrst(modifier->connect(message, dest));
        checkrst(modifier->doIt());

        return MStatus::kSuccess;
    }

    MStatus Utils::skipAddAttr(
        const MFnDependencyNode& depFn,
        const std::string_view findAttr,
        const std::string_view skipAttr,
        MString& skip)
    {
        MStatus st;

        const auto plug = depFn.findPlug(findAttr.data(), false, &st);
        checkrdef(st);

        const auto isLocked = plug.isLocked(&st);
        checkrdef(st);

        if (isLocked) {
            skip += skipAttr.data();
        }

        return MStatus::kSuccess;
    }
}