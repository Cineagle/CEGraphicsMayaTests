module;
#include "Cgrt.StatusCheck.h"
#include <maya/MPxLocatorNode.h>
#include <maya/MObject.h>
#include <maya/MVector.h>
#include <maya/MPlug.h>
#include <maya/MDataBlock.h>
#include <maya/MTypeId.h>
#include <maya/MFnNumericAttribute.h>
#include <maya/MFnTypedAttribute.h>
#include <maya/MFnEnumAttribute.h>
#include <maya/MFnNumericData.h>
#include <maya/MPoint.h>
#include <maya/MPointArray.h>
#include <maya/MFnNurbsCurve.h>
#include <maya/MFnDagNode.h>
#include <maya/MFnStringData.h>
#include <maya/MString.h>
#include <maya/MIntArray.h>
#include <maya/MFloatPointArray.h>
#include <maya/MFnMesh.h>
#include <maya/MFnMeshData.h>
#include <maya/MDagPath.h>
#include <maya/MStringArray.h>
#include <maya/MPxDrawOverride.h>
#include <maya/MUserData.h>
#include <maya/MFnMessageAttribute.h>
#include <maya/MUIDrawManager.h>
#include <maya/MViewport2Renderer.h>
#include <maya/MGlobal.h>
#include <maya/M3dView.h>
#include <maya/MTransformationMatrix.h>
#include <maya/MMatrix.h>
#include <maya/MFnCamera.h>
#include <maya/MFnPointArrayData.h>
#include <maya/MDataHandle.h>


export module Cgrt.CatmullRom;
export import Cgrt.DrawOverrideRegistration;
export import Cgrt.NodeRegistration;
import Cgrt.Utils;
import Cgr.CatmullRomSpline;
import std;


export namespace Cgrt
{
	class CatmullRom :
		public NodeRegistration<CatmullRom>,
		public MPxLocatorNode
	{
	public:
		static void* creator();
		static MStatus initialize();
		virtual MStatus compute(const MPlug& plug, MDataBlock& data) override final;
		virtual MStatus setDependentsDirty(const MPlug& plug, MPlugArray& plugArray) override final;
	private:
		static MStatus createAttributes();

		MStatus update_setPoints(MDataBlock& data)&;

		MStatus update_pushPointFront(MDataBlock& data)&;
		MStatus update_pushPointBack(MDataBlock& data)&;

		MStatus update_insertPointBeforePointIndex(MDataBlock& data)&;
		MStatus update_insertPointAfterPointIndex(MDataBlock& data)&;
		MStatus update_insertPointAtParameter(MDataBlock& data)&;
		MStatus update_insertPointAtLength(MDataBlock& data)&;
		MStatus update_insertPointAtLengthRatio(MDataBlock& data)&;
		MStatus update_insertPointAtClosestPoint(MDataBlock& data)&;
		MStatus update_insertPointAtSegmentIndex(MDataBlock& data)&;

		MStatus update_replacePoint(MDataBlock& data)&;
		MStatus update_removePoint(MDataBlock& data)&;

		MStatus update_reverse(MDataBlock& data)&;

		MStatus update_boundary(MDataBlock& data)&;
		MStatus update_setBoundary(MDataBlock& data)&;

		MStatus update_pointsCount_Out_(MDataBlock& data)&;
		MStatus update_points(MDataBlock& data)&;
		MStatus update_pointsView(MDataBlock& data)&;
		
		MStatus update_boundingBoxes(MDataBlock& data)&;
		MStatus update_totalBoundingBox_Out_(MDataBlock& data)&;
		MStatus update_segmentBoundingBox_Out_(MDataBlock& data)&;

		MStatus update_pointIndexByParameter_Out_(MDataBlock& data)&;
		MStatus update_pointIndexByLength_Out_(MDataBlock& data)&;
		MStatus update_pointIndexByLengthRatio_Out_(MDataBlock& data)&;
		MStatus update_pointIndexByClosestPoint_Out_(MDataBlock& data)&;

		MStatus update_adaptiveSample(MDataBlock& data)&;

		MStatus update_pointByPointIndex_TOut_(MDataBlock& data)&;
		MStatus update_pointByParameter_TOut_(MDataBlock& data)&;
		MStatus update_pointByLength_TOut_(MDataBlock& data)&;
		MStatus update_pointByLengthRatio_TOut_(MDataBlock& data)&;
		MStatus update_closestPoint_TOut_(MDataBlock& data)&;

		MStatus update_segmentsCount_Out_(MDataBlock& data)&;
		MStatus update_segmentIndexByParameter_Out_(MDataBlock& data)&;
		MStatus update_segmentIndexByLength_Out_(MDataBlock& data)&;
		MStatus update_segmentIndexByLengthRatio_Out_(MDataBlock& data)&;
		MStatus update_segmentIndexByClosestPoint_Out_(MDataBlock& data)&;
		
		MStatus update_parameterByPointIndex_Out_(MDataBlock& data)&;
		MStatus update_parameterByLength_Out_(MDataBlock& data)&;
		MStatus update_parameterByLengthRatio_Out_(MDataBlock& data)&;
		MStatus update_parameterByClosestPoint_Out_(MDataBlock& data)&;
		
		MStatus update_length_Out_(MDataBlock& data)&;
		MStatus update_lengthByPointIndex_Out_(MDataBlock& data)&;
		MStatus update_lengthByParameter_Out_(MDataBlock& data)&;
		MStatus update_lengthByLengthRatio_Out_(MDataBlock& data)&;
		MStatus update_lengthRatioByLength_Out_(MDataBlock& data)&;
		MStatus update_lengthByClosestPoint_Out_(MDataBlock& data)&;

		MStatus update_tangentByPointIndex_TOut_(MDataBlock& data)&;
		MStatus update_tangentByParameter_TOut_(MDataBlock& data)&;
		MStatus update_tangentByLength_TOut_(MDataBlock& data)&;
		MStatus update_tangentByLengthRatio_TOut_(MDataBlock& data)&;
		MStatus update_tangentByClosestPoint_TOut_(MDataBlock& data)&;

		MStatus update_normalByPointIndex_TOut_(MDataBlock& data)&;
		MStatus update_normalByParameter_TOut_(MDataBlock& data)&;
		MStatus update_normalByLength_TOut_(MDataBlock& data)&;
		MStatus update_normalByLengthRatio_TOut_(MDataBlock& data)&;
		MStatus update_normalByClosestPoint_TOut_(MDataBlock& data)&;

		MStatus update_curvatureByPointIndex_Out_(MDataBlock& data)&;
		MStatus update_curvatureByParameter_Out_(MDataBlock& data)&;
		MStatus update_curvatureByLength_Out_(MDataBlock& data)&;
		MStatus update_curvatureByLengthRatio_TOut_(MDataBlock& data)&;
		MStatus update_curvatureByClosestPoint_TOut_(MDataBlock& data)&;

		MStatus update_basisByPointIndex_TOut_(MDataBlock& data)&;
		MStatus update_basisByParameter_TOut_(MDataBlock& data)&;
		MStatus update_basisByLength_TOut_(MDataBlock& data)&;
		MStatus update_basisByLengthRatio_TOut_(MDataBlock& data)&;
		MStatus update_basisByClosestPoint_TOut_(MDataBlock& data)&;

		MStatus update_adaptiveBasises(MDataBlock& data)&;
	public:
		static constexpr std::string_view option{ "cmr_CatmullRom" };
		inline static const MTypeId id{ Utils::registrationPrefix, 4 };
		static constexpr MPxNode::Type type{ MPxNode::kLocatorNode };
		inline static const MString classification{ "drawdb/geometry/CatmullRom" };

		inline static MObject splineLineColor;
		inline static MObject splineLineStyle;
		inline static MObject splineLineWidth;

		inline static MObject adaptiveSamplePointsColor;
		inline static MObject adaptiveSamplePointSize;

		inline static MObject originPointsColor;
		inline static MObject originPointSize;

		inline static MObject boundingBoxesLineColor;
		inline static MObject boundingBoxesLineStyle;
		inline static MObject boundingBoxesLineWidth;

		inline static MObject adaptiveeBasisesLineWidth;

		inline static MObject splineAdaptivePointsBlock;
		inline static MObject splineOriginPointsBlock;
		inline static MObject boundingBoxesPointsBlock;

		inline static MObject worldUpSplineAdaptivePointsBlock;
		inline static MObject worldUpSplineOriginPointsBlock;

		inline static MObject adaptiveeBasisesTanBlock;
		inline static MObject adaptiveeBasisesBinBlock;
		inline static MObject adaptiveeBasisesNorBlock;
	private:
		inline static MObject curve_In_;
		inline static MObject worldUpCurve_In_;

		inline static MObject pushPointFront_In_;
		inline static MObject pushPointBack_In_;

		inline static MObject insertPointBeforePointIndex_In_;
		inline static MObject insertPointAfterPointIndex_In_;
		inline static MObject insertPointAtParameter_In_;
		inline static MObject insertPointAtLength_In_;
		inline static MObject insertPointAtLengthRatio_In_;
		inline static MObject insertPointAtClosestPoint_In_;
		inline static MObject insertPointAtSegmentIndex_In_;
		
		inline static MObject replacePoint_In_;
		inline static MObject removePoint_In_;

		inline static MObject reverse_In_;

		inline static MObject boundary_TextOut_;
		inline static MObject setBoundary_In_;

		inline static MObject pointsCount_Out_;
		inline static MObject pointsCount_TextOut_;

		inline static MObject totalBoundingBox_Out_;
		inline static MObject segmentBoundingBox_In_;
		inline static MObject segmentBoundingBox_Out_;

		inline static MObject pointIndexByParameter_Out_;
		inline static MObject pointIndexByParameter_TextOut_;

		inline static MObject pointIndexByLength_Out_;
		inline static MObject pointIndexByLength_TextOut_;

		inline static MObject pointIndexByLengthRatio_Out_;
		inline static MObject pointIndexByLengthRatio_TextOut_;

		inline static MObject pointIndexByClosestPoint_Out_;
		inline static MObject pointIndexByClosestPoint_TextOut_;

		inline static MObject adaptiveSampleTolerance_In_;
		inline static MObject adaptiveSampleUseCameraPos_In_;
		inline static MObject adaptiveSampleReferenceDistance_In_;
		inline static MObject adaptiveSampleMinDistance_In_;
		inline static MObject adaptiveSampleMaxDistance_In_;

		inline static MObject pointIndex_In_;
		inline static MObject pointByPointIndex_TXOut_;
		inline static MObject pointByPointIndex_TYOut_;
		inline static MObject pointByPointIndex_TZOut_;
		inline static MObject pointByPointIndex_TOut_;

		inline static MObject tParam_In_;
		inline static MObject pointByParameter_TXOut_;
		inline static MObject pointByParameter_TYOut_;
		inline static MObject pointByParameter_TZOut_;
		inline static MObject pointByParameter_TOut_;

		inline static MObject length_In_;
		inline static MObject pointByLength_TXOut_;
		inline static MObject pointByLength_TYOut_;
		inline static MObject pointByLength_TZOut_;
		inline static MObject pointByLength_TOut_;

		inline static MObject lengthRatio_In_;
		inline static MObject pointByLengthRatio_TXOut_;
		inline static MObject pointByLengthRatio_TYOut_;
		inline static MObject pointByLengthRatio_TZOut_;
		inline static MObject pointByLengthRatio_TOut_;

		inline static MObject targetPoint_TXIn_;
		inline static MObject targetPoint_TYIn_;
		inline static MObject targetPoint_TZIn_;
		inline static MObject targetPoint_TIn_;

		inline static MObject closestPoint_TXOut_;
		inline static MObject closestPoint_TYOut_;
		inline static MObject closestPoint_TZOut_;
		inline static MObject closestPoint_TOut_;

		inline static MObject segmentsCount_Out_;

		inline static MObject segmentIndexByParameter_Out_;
		inline static MObject segmentIndexByParameter_TextOut_;

		inline static MObject segmentIndexByLength_Out_;
		inline static MObject segmentIndexByLength_TextOut_;

		inline static MObject segmentIndexByLengthRatio_Out_;
		inline static MObject segmentIndexByLengthRatio_TextOut_;

		inline static MObject segmentIndexByClosestPoint_Out_;
		inline static MObject segmentIndexByClosestPoint_TextOut_;

		inline static MObject parameterByPointIndex_Out_;
		inline static MObject parameterByPointIndex_TextOut_;

		inline static MObject parameterByLength_Out_;
		inline static MObject parameterByLength_TextOut_;

		inline static MObject parameterByLengthRatio_Out_;
		inline static MObject parameterByLengthRatio_TextOut_;

		inline static MObject parameterByClosestPoint_Out_;
		inline static MObject parameterByClosestPoint_TextOut_;

		inline static MObject length_Out_;
		inline static MObject length_TextOut_;

		inline static MObject lengthByPointIndex_Out_;
		inline static MObject lengthByPointIndex_TextOut_;

		inline static MObject lengthByParameter_Out_;
		inline static MObject lengthByParameter_TextOut_;

		inline static MObject lengthByLengthRatio_Out_;
		inline static MObject lengthByLengthRatio_TextOut_;

		inline static MObject lengthRatioByLength_Out_;
		inline static MObject lengthRatioByLength_TextOut_;

		inline static MObject lengthByClosestPoint_Out_;
		inline static MObject lengthByClosestPoint_TextOut_;

		inline static MObject tangenNormalNormalized_In_;

		inline static MObject tangentByPointIndex_TXOut_;
		inline static MObject tangentByPointIndex_TYOut_;
		inline static MObject tangentByPointIndex_TZOut_;
		inline static MObject tangentByPointIndex_TOut_;
		
		inline static MObject tangentByParameter_TXOut_;
		inline static MObject tangentByParameter_TYOut_;
		inline static MObject tangentByParameter_TZOut_;
		inline static MObject tangentByParameter_TOut_;

		inline static MObject tangentByLength_TXOut_;
		inline static MObject tangentByLength_TYOut_;
		inline static MObject tangentByLength_TZOut_;
		inline static MObject tangentByLength_TOut_;

		inline static MObject tangentByLengthRatio_TXOut_;
		inline static MObject tangentByLengthRatio_TYOut_;
		inline static MObject tangentByLengthRatio_TZOut_;
		inline static MObject tangentByLengthRatio_TOut_;

		inline static MObject tangentByClosestPoint_TXOut_;
		inline static MObject tangentByClosestPoint_TYOut_;
		inline static MObject tangentByClosestPoint_TZOut_;
		inline static MObject tangentByClosestPoint_TOut_;

		inline static MObject normalByPointIndex_TXOut_;
		inline static MObject normalByPointIndex_TYOut_;
		inline static MObject normalByPointIndex_TZOut_;
		inline static MObject normalByPointIndex_TOut_;

		inline static MObject normalByParameter_TXOut_;
		inline static MObject normalByParameter_TYOut_;
		inline static MObject normalByParameter_TZOut_;
		inline static MObject normalByParameter_TOut_;

		inline static MObject normalByLength_TXOut_;
		inline static MObject normalByLength_TYOut_;
		inline static MObject normalByLength_TZOut_;
		inline static MObject normalByLength_TOut_;

		inline static MObject normalByLengthRatio_TXOut_;
		inline static MObject normalByLengthRatio_TYOut_;
		inline static MObject normalByLengthRatio_TZOut_;
		inline static MObject normalByLengthRatio_TOut_;

		inline static MObject normalByClosestPoint_TXOut_;
		inline static MObject normalByClosestPoint_TYOut_;
		inline static MObject normalByClosestPoint_TZOut_;
		inline static MObject normalByClosestPoint_TOut_;

		inline static MObject curvatureByPointIndex_Out_;
		inline static MObject curvatureByPointIndex_TextOut_;

		inline static MObject curvatureByParameter_Out_;
		inline static MObject curvatureByParameter_TextOut_;

		inline static MObject curvatureByLength_Out_;
		inline static MObject curvatureByLength_TextOut_;

		inline static MObject curvatureByLengthRatio_Out_;
		inline static MObject curvatureByLengthRatio_TextOut_;

		inline static MObject curvatureByClosestPoint_Out_;
		inline static MObject curvatureByClosestPoint_TextOut_;

		inline static MObject basisByPointIndex_TanTXOut_;
		inline static MObject basisByPointIndex_TanTYOut_;
		inline static MObject basisByPointIndex_TanTZOut_;
		inline static MObject basisByPointIndex_TanTOut_;

		inline static MObject basisByPointIndex_BinTXOut_;
		inline static MObject basisByPointIndex_BinTYOut_;
		inline static MObject basisByPointIndex_BinTZOut_;
		inline static MObject basisByPointIndex_BinTOut_;

		inline static MObject basisByPointIndex_NorTXOut_;
		inline static MObject basisByPointIndex_NorTYOut_;
		inline static MObject basisByPointIndex_NorTZOut_;
		inline static MObject basisByPointIndex_NorTOut_;

		inline static MObject basisByParameter_TanTXOut_;
		inline static MObject basisByParameter_TanTYOut_;
		inline static MObject basisByParameter_TanTZOut_;
		inline static MObject basisByParameter_TanTOut_;

		inline static MObject basisByParameter_BinTXOut_;
		inline static MObject basisByParameter_BinTYOut_;
		inline static MObject basisByParameter_BinTZOut_;
		inline static MObject basisByParameter_BinTOut_;

		inline static MObject basisByParameter_NorTXOut_;
		inline static MObject basisByParameter_NorTYOut_;
		inline static MObject basisByParameter_NorTZOut_;
		inline static MObject basisByParameter_NorTOut_;

		inline static MObject basisByLength_TanTXOut_;
		inline static MObject basisByLength_TanTYOut_;
		inline static MObject basisByLength_TanTZOut_;
		inline static MObject basisByLength_TanTOut_;

		inline static MObject basisByLength_BinTXOut_;
		inline static MObject basisByLength_BinTYOut_;
		inline static MObject basisByLength_BinTZOut_;
		inline static MObject basisByLength_BinTOut_;

		inline static MObject basisByLength_NorTXOut_;
		inline static MObject basisByLength_NorTYOut_;
		inline static MObject basisByLength_NorTZOut_;
		inline static MObject basisByLength_NorTOut_;

		inline static MObject basisByLengthRatio_TanTXOut_;
		inline static MObject basisByLengthRatio_TanTYOut_;
		inline static MObject basisByLengthRatio_TanTZOut_;
		inline static MObject basisByLengthRatio_TanTOut_;

		inline static MObject basisByLengthRatio_BinTXOut_;
		inline static MObject basisByLengthRatio_BinTYOut_;
		inline static MObject basisByLengthRatio_BinTZOut_;
		inline static MObject basisByLengthRatio_BinTOut_;

		inline static MObject basisByLengthRatio_NorTXOut_;
		inline static MObject basisByLengthRatio_NorTYOut_;
		inline static MObject basisByLengthRatio_NorTZOut_;
		inline static MObject basisByLengthRatio_NorTOut_;

		inline static MObject basisByClosestPoint_TanTXOut_;
		inline static MObject basisByClosestPoint_TanTYOut_;
		inline static MObject basisByClosestPoint_TanTZOut_;
		inline static MObject basisByClosestPoint_TanTOut_;

		inline static MObject basisByClosestPoint_BinTXOut_;
		inline static MObject basisByClosestPoint_BinTYOut_;
		inline static MObject basisByClosestPoint_BinTZOut_;
		inline static MObject basisByClosestPoint_BinTOut_;

		inline static MObject basisByClosestPoint_NorTXOut_;
		inline static MObject basisByClosestPoint_NorTYOut_;
		inline static MObject basisByClosestPoint_NorTZOut_;
		inline static MObject basisByClosestPoint_NorTOut_;

		inline static MObject adaptiveeBasisesFrameOrientation_In_;
		inline static MObject adaptiveeBasisesUseWorldUpSpline_In_;
		inline static MObject adaptiveeBasisesWorldUpOrientation_In_;

		MFnNurbsCurve curveFn_;
		Cgr::CatmullRomSpline spline_;

		MFnNurbsCurve worldUpCurveFn_;
		Cgr::CatmullRomSpline worldUpSpline_;
		
		double closestPointParam_{};

		bool setPoints_State_{ true };

		bool pushPointFront_State_{};
		bool pushPointBack_State_{};

		bool insertPointBeforePointIndex_State_{};
		bool insertPointAfterPointIndex_State_{};
		bool insertPointAtParameter_State_{};
		bool insertPointAtLength_State_{};
		bool insertPointAtLengthRatio_State_{};
		bool insertPointAtClosestPoint_State_{};
		bool insertPointAtSegmentIndex_State_{};

		bool replacePoint_State_{};
		bool removePoint_State_{};

		bool reverse_State_{};

		bool setBoundary_State_{};
	};


	class CatmullRomDraw :
		public DrawOverrideRegistration<CatmullRomDraw>,
		public MPxDrawOverride
	{
	public:
		class Data : public MUserData {
		public:
			MStatus obtainAdaptiveSamplePoints(MObject drawNode)&;
			MStatus obtainSplineOriginPoints(MObject drawNode)&;
			MStatus obtainBoundingBoxesPoints(MObject drawNode)&;
			MStatus obtainWorldUpAdaptiveSamplePoints(MObject drawNode)&;
			MStatus obtainWorldUpSplineOriginPoints(MObject drawNode)&;
			MStatus obtainAdaptiveBasisesTangents(MObject drawNode)&;
			MStatus obtainAdaptiveBasisesBinormals(MObject drawNode)&;
			MStatus obtainAdaptiveBasisesNormals(MObject drawNode)&;

			MStatus obtainSplineLineColor(MObject drawNode)&;
			MStatus obtainSplineLineStyle(MObject drawNode)&;
			MStatus obtainSplineLineWidth(MObject drawNode)&;

			MStatus obtainAdaptivePointsColor(MObject drawNode)&;
			MStatus obtainAdaptivePointsSize(MObject drawNode)&;

			MStatus obtainOriginPointsColor(MObject drawNode)&;
			MStatus obtainOriginPointsSize(MObject drawNode)&;

			MStatus obtainBoundingBoxesLineColor(MObject drawNode)&;
			MStatus obtainBoundingBoxesLineStyle(MObject drawNode)&;
			MStatus obtainBoundingBoxesLineWidth(MObject drawNode)&;

			MStatus obtainAdaptiveBasisesWidth(MObject drawNode)&;
		public:
			static constexpr std::string_view option{ "CatmullRomDraw_Data" };

			MPointArray adaptiveSamplePoints;
			MPointArray originPoints;
			MPointArray boundingBoxesPoints;
			MPointArray worldUpAdaptiveSamplePoints;
			MPointArray worldUpOriginPoints;
			MPointArray adaptiveBasisesTangents;
			MPointArray adaptiveBasisesBinormals;
			MPointArray adaptiveBasisesNormals;

			MColor splineLineColor;
			MUIDrawManager::LineStyle splineLineStyle{ MUIDrawManager::kSolid };
			float splineLineWidth{};

			MColor adaptivePointsColor;
			float adaptivePointSize{};

			MColor originPointsColor;
			float originPointSize{};

			MColor boundingBoxesLineColor;
			MUIDrawManager::LineStyle boundingBoxesLineStyle{ MUIDrawManager::kSolid };
			float boundingBoxesLineWidth{};

			float adaptiveeBasisesLineWidth{};
		};
	private:
		CatmullRomDraw(const MObject& node);
	public:
		static MPxDrawOverride* creator(const MObject& node);
		MHWRender::DrawAPI supportedDrawAPIs() const override;

		virtual MUserData* prepareForDraw(
			const MDagPath& nodePath,
			const MDagPath& cameraPath,
			const MFrameContext& frameContext,
			MUserData* oldData) override final;

		virtual bool hasUIDrawables() const noexcept override;

		virtual void addUIDrawables(
			const MDagPath& nodePath,
			MUIDrawManager& drawManager,
			const MFrameContext& frameContext,
			const MUserData* data) override final;

		virtual bool isBounded(
			const MDagPath& nodePath, 
			const MDagPath& cameraPath) const noexcept override;

		void drawSpline(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawAdaptivePoints(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawOriginPoints(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawBoundingBoxes(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawWorldUpSpline(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawWorldUpOriginPoints(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
		void drawAdaptiveBasises(MUIDrawManager& drawManager, const CatmullRomDraw::Data* data)&;
	public:
		static constexpr std::string_view option{ "dv_CatmullRomDraw" };
		inline static const MString classification{ "drawdb/geometry/CatmullRom" };
		inline static const MString drawRegistrantId{ "CatmullRomPlugin" };
	};
}

namespace Cgrt
{
	void* CatmullRom::creator() {
		return new CatmullRom;
	}

	MStatus CatmullRom::initialize() {
		checkrst(createAttributes());
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::createAttributes() {
		MFnTypedAttribute tAttr;
		MFnNumericAttribute nAttr;
		MFnEnumAttribute eAttr;

		MStatus st;

		splineLineColor = nAttr.create("splineLineColor", "spllincolpc", MFnNumericData::k3Float, 0.0,
			&st);
		checkrst(st);
		checkrst(nAttr.setDefault(0.67f, 0.67f, 0.67f));
		checkrst(nAttr.setUsedAsColor(true));
		checkrst(addAttribute(splineLineColor));

		splineLineStyle = eAttr.create("splineLineStyle", "splls", MUIDrawManager::kSolid, &st);
		checkrst(st);
		checkrst(eAttr.addField("Solid", MUIDrawManager::kSolid));
		checkrst(eAttr.addField("Shortdotted", MUIDrawManager::kShortDotted));
		checkrst(eAttr.addField("Shortdashed", MUIDrawManager::kShortDashed));
		checkrst(eAttr.addField("Dashed", MUIDrawManager::kDashed));
		checkrst(eAttr.addField("Dotted", MUIDrawManager::kDotted));
		checkrst(addAttribute(splineLineStyle));

		splineLineWidth = nAttr.create("splineLineWidth", "spllw", MFnNumericData::kFloat, 0.8f,
			&st);
		checkrst(st);
		checkrst(addAttribute(splineLineWidth));



		adaptiveSamplePointsColor = nAttr.create("adaptiveSamplePointsColor", "adspocol", 
			MFnNumericData::k3Float, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setDefault(0.67f, 0.67f, 0.67f));
		checkrst(nAttr.setUsedAsColor(true));
		checkrst(addAttribute(adaptiveSamplePointsColor));

		adaptiveSamplePointSize = nAttr.create("adaptiveSamplePointSize", "adsposz", 
			MFnNumericData::kFloat, 0.8f, &st);
		checkrst(st);
		checkrst(addAttribute(adaptiveSamplePointSize));



		originPointsColor = nAttr.create("originPointsColor", "orpocol",
			MFnNumericData::k3Float, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setDefault(0.67f, 0.67f, 0.67f));
		checkrst(nAttr.setUsedAsColor(true));
		checkrst(addAttribute(originPointsColor));

		originPointSize = nAttr.create("originPointSize", "orposz",
			MFnNumericData::kFloat, 0.8f, &st);
		checkrst(st);
		checkrst(addAttribute(originPointSize));



		boundingBoxesLineColor = nAttr.create("boundingBoxesLineColor", "bblincolpc", 
			MFnNumericData::k3Float, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setDefault(0.67f, 0.67f, 0.67f));
		checkrst(nAttr.setUsedAsColor(true));
		checkrst(addAttribute(boundingBoxesLineColor));

		boundingBoxesLineStyle = eAttr.create("boundingBoxesLineStyle", "bbls", 
			MUIDrawManager::kSolid, &st);
		checkrst(st);
		checkrst(eAttr.addField("solid", MUIDrawManager::kSolid));
		checkrst(eAttr.addField("shortdotted", MUIDrawManager::kShortDotted));
		checkrst(eAttr.addField("shortdashed", MUIDrawManager::kShortDashed));
		checkrst(eAttr.addField("dashed", MUIDrawManager::kDashed));
		checkrst(eAttr.addField("dotted", MUIDrawManager::kDotted));
		checkrst(addAttribute(boundingBoxesLineStyle));

		boundingBoxesLineWidth = nAttr.create("boundingBoxesLineWidth", "bblw", 
			MFnNumericData::kFloat, 0.8f, &st);
		checkrst(st);
		checkrst(addAttribute(boundingBoxesLineWidth));

		adaptiveeBasisesLineWidth = nAttr.create("adaptiveeBasisesLineWidth", "adblw",
			MFnNumericData::kFloat, 0.8f, &st);
		checkrst(st);
		checkrst(addAttribute(adaptiveeBasisesLineWidth));



		splineAdaptivePointsBlock = tAttr.create("splineAdaptivePointsBlock", "spladpobl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(splineAdaptivePointsBlock));

		splineOriginPointsBlock = tAttr.create("splineOriginPointsBlock", "splorpobl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(splineOriginPointsBlock));

		boundingBoxesPointsBlock = tAttr.create("boundingBoxesPointsBloc", "bbpobl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(boundingBoxesPointsBlock));

		worldUpSplineAdaptivePointsBlock = tAttr.create("worldUpSplineAdaptivePointsBlock", "wupspladpobl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(worldUpSplineAdaptivePointsBlock));

		worldUpSplineOriginPointsBlock = tAttr.create("worldUpSplineOriginPointsBlock", "wupsplorpobl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(worldUpSplineOriginPointsBlock));

		adaptiveeBasisesTanBlock = tAttr.create("adaptiveeBasisesTanBlock", "adbastbl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(adaptiveeBasisesTanBlock));

		adaptiveeBasisesBinBlock = tAttr.create("adaptiveeBasisesBinBlock", "adbasbbl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(adaptiveeBasisesBinBlock));

		adaptiveeBasisesNorBlock = tAttr.create("adaptiveeBasisesNorBlock", "adbasnbl",
			MFnData::kPointArray, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setHidden(true));
		checkrst(tAttr.setConnectable(false));
		checkrst(addAttribute(adaptiveeBasisesNorBlock));



		curve_In_ = tAttr.create("curve_In", "crvin", MFnData::kNurbsCurve, MObject::kNullObj,
			&st);
		checkrst(st);
		checkrst(tAttr.setReadable(false));
		checkrst(addAttribute(curve_In_));

		worldUpCurve_In_ = tAttr.create("worldUpCurve_In", "wucrvin", MFnData::kNurbsCurve, 
			MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setReadable(false));
		checkrst(addAttribute(worldUpCurve_In_));



		pushPointFront_In_ = nAttr.create("pushPointFront_In", "pupofin", MFnNumericData::kBoolean,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(pushPointFront_In_));

		pushPointBack_In_ = nAttr.create("pushPointBack_In", "pupobin", MFnNumericData::kBoolean,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(pushPointBack_In_));



		insertPointBeforePointIndex_In_ = eAttr.create("insertPointBeforePointIndex_In", "inspobpidxin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("IndexByParameter", 1));
		checkrst(eAttr.addField("IndexByLemgth", 2));
		checkrst(eAttr.addField("IndexByLemgthRatio", 3));
		checkrst(eAttr.addField("IndexByClosestPoint", 4));
		checkrst(eAttr.addField("Index 100", 100));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointBeforePointIndex_In_));

		insertPointAfterPointIndex_In_ = eAttr.create("insertPointAfterPointIndex_In", "inspoapidxin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("IndexByParameter", 1));
		checkrst(eAttr.addField("IndexByLemgth", 2));
		checkrst(eAttr.addField("IndexByLemgthRatio", 3));
		checkrst(eAttr.addField("IndexByClosestPoint", 4));
		checkrst(eAttr.addField("Index 100", 100));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAfterPointIndex_In_));

		insertPointAtParameter_In_ = eAttr.create("insertPointAtParameter_In", "inspoaparin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("ProjectOnCurve", 1));
		checkrst(eAttr.addField("ExactTarget", 2));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAtParameter_In_));

		insertPointAtLength_In_ = eAttr.create("insertPointAtLength_In", "inspoalenin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("ProjectOnCurve", 1));
		checkrst(eAttr.addField("ExactTarget", 2));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAtLength_In_));

		insertPointAtLengthRatio_In_ = eAttr.create("insertPointAtLengthRatio_In", "inspoalenrin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("ProjectOnCurve", 1));
		checkrst(eAttr.addField("ExactTarget", 2));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAtLengthRatio_In_));

		insertPointAtClosestPoint_In_ = eAttr.create("insertPointAtClosestPoint_In", "inspoacpin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("ProjectOnCurve", 1));
		checkrst(eAttr.addField("ExactTarget", 2));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAtClosestPoint_In_));

		insertPointAtSegmentIndex_In_ = eAttr.create("insertPointAtSegmentIndex_In", "inspoasegidxin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("ProjectOnCurve", 1));
		checkrst(eAttr.addField("ExactTarget", 2));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(insertPointAtSegmentIndex_In_));



		replacePoint_In_ = eAttr.create("replacePoint_In", "reppoin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("None", 0));
		checkrst(eAttr.addField("IndexByParameter", 1));
		checkrst(eAttr.addField("IndexByLemgth", 2));
		checkrst(eAttr.addField("IndexByLemgthRatio", 3));
		checkrst(eAttr.addField("IndexByClosestPoint", 4));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(replacePoint_In_));

		removePoint_In_ = eAttr.create("removePoint_In_", "rempoin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("0", 0));
		checkrst(eAttr.addField("1", 1));
		checkrst(eAttr.addField("2", 2));
		checkrst(eAttr.addField("3", 3));
		checkrst(eAttr.addField("100", 100));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(removePoint_In_));



		reverse_In_ = nAttr.create("reverse_In", "revin", MFnNumericData::kBoolean,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(reverse_In_));



		MFnStringData stringFn;
		auto defaultText = stringFn.create("Opened", &st);
		checkrst(st);

		boundary_TextOut_ = tAttr.create("boundary_TextOut", "boutout", MFnData::kString, 
			defaultText, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(boundary_TextOut_));

		setBoundary_In_ = eAttr.create("setBoundary_In", "setbouin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("Opened", 0));
		checkrst(eAttr.addField("Closed", 1));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(setBoundary_In_));



		pointsCount_Out_ = nAttr.create("pointsCount_Out", "pocout", MFnNumericData::kInt64,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointsCount_Out_));

		pointsCount_TextOut_ = tAttr.create("pointsCount_TextOut_", "poctout", MFnData::kString,
			defaultText, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(pointsCount_TextOut_));



		totalBoundingBox_Out_ = tAttr.create("totalBoundingBox_Out", "totboboxout", MFnData::kMesh, 
			MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(totalBoundingBox_Out_));

		segmentBoundingBox_In_ = eAttr.create("segmentBoundingBox_In", "segbobin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("0", 0));
		checkrst(eAttr.addField("1", 1));
		checkrst(eAttr.addField("2", 2));
		checkrst(eAttr.addField("3", 3));
		checkrst(eAttr.addField("4", 4));
		checkrst(eAttr.addField("5", 5));
		checkrst(eAttr.addField("100", 100));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(segmentBoundingBox_In_));

		segmentBoundingBox_Out_ = tAttr.create("segmentBoundingBox_Out", "segbobout", MFnData::kMesh,
			MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(segmentBoundingBox_Out_));



		pointIndexByParameter_Out_ = nAttr.create("pointIndexByParameter_Out", "poidxbpout", 
			MFnNumericData::kInt64, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByParameter_Out_));

		pointIndexByParameter_TextOut_ = tAttr.create("pointIndexByParameter_TextOut", "poidxbptout", 
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByParameter_TextOut_));

		pointIndexByLength_Out_ = nAttr.create("pointIndexByLength_Out", "poidxblout",
			MFnNumericData::kInt64, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByLength_Out_));

		pointIndexByLength_TextOut_ = tAttr.create("pointIndexByLength_TextOut", "poidxbltout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByLength_TextOut_));

		pointIndexByLengthRatio_Out_ = nAttr.create("pointIndexByLengthRatio_Out", "poidxblrout",
			MFnNumericData::kInt64, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByLengthRatio_Out_));

		pointIndexByLengthRatio_TextOut_ = tAttr.create("pointIndexByLengthRatio_TextOut", "poidxblrtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByLengthRatio_TextOut_));

		pointIndexByClosestPoint_Out_ = nAttr.create("pointIndexByClosestPoint_Out", "poidxbcpout",
			MFnNumericData::kInt64, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByClosestPoint_Out_));

		pointIndexByClosestPoint_TextOut_ = tAttr.create("pointIndexByClosestPoint_TextOut", "poidxbcptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(pointIndexByClosestPoint_TextOut_));



		adaptiveSampleTolerance_In_ = nAttr.create("adaptiveSampleTolerance_In", "adasamtin",
			MFnNumericData::kDouble, 0.01, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveSampleTolerance_In_));

		adaptiveSampleUseCameraPos_In_ = nAttr.create("adaptiveSampleUseCameraPos_In", "adasamucpin",
			MFnNumericData::kBoolean, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveSampleUseCameraPos_In_));

		adaptiveSampleReferenceDistance_In_ = nAttr.create("adaptiveSampleReferenceDistance_In", "adasamrdin",
			MFnNumericData::kDouble, 2.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveSampleReferenceDistance_In_));

		adaptiveSampleMinDistance_In_ = nAttr.create("adaptiveSampleMinDistance_In", "adasammindin",
			MFnNumericData::kDouble, 0.05, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveSampleMinDistance_In_));

		adaptiveSampleMaxDistance_In_ = nAttr.create("adaptiveSampleMaxDistance_In", "adasammaxdin",
			MFnNumericData::kDouble, 25.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveSampleMaxDistance_In_));



		pointIndex_In_ = eAttr.create("pointIndex_In", "poidxin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("0", 0));
		checkrst(eAttr.addField("1", 1));
		checkrst(eAttr.addField("2", 2));
		checkrst(eAttr.addField("3", 3));
		checkrst(eAttr.addField("4", 4));
		checkrst(eAttr.addField("5", 5));
		checkrst(eAttr.addField("100", 100));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(pointIndex_In_));

		pointByPointIndex_TXOut_ = nAttr.create("pointByPointIndex_TXOut", "pobpidxtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByPointIndex_TYOut_ = nAttr.create("pointByPointIndex_TYOut", "pobpidxtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByPointIndex_TZOut_ = nAttr.create("pointByPointIndex_TZOut", "pobpidxtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByPointIndex_TOut_ = nAttr.create("pointByPointIndex_TOut", "pobpidxtout",
			pointByPointIndex_TXOut_, pointByPointIndex_TYOut_, pointByPointIndex_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointByPointIndex_TOut_));



		tParam_In_ = nAttr.create("tParam_In", "tparin", MFnNumericData::kDouble,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(tParam_In_));

		pointByParameter_TXOut_ = nAttr.create("pointByParameter_TXOut", "pobpartxout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByParameter_TYOut_ = nAttr.create("pointByParameter_TYOut", "pobpartyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByParameter_TZOut_ = nAttr.create("pointByParameter_TZOut", "pobpartzout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByParameter_TOut_ = nAttr.create("pointByParameter_TOut", "pobpartout", 
			pointByParameter_TXOut_, pointByParameter_TYOut_, pointByParameter_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointByParameter_TOut_));



		length_In_ = nAttr.create("length_In", "lgtin", MFnNumericData::kDouble,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(length_In_));

		pointByLength_TXOut_ = nAttr.create("pointByLength_TXOut", "poblentxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLength_TYOut_ = nAttr.create("pointByLength_TYOut", "poblentyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLength_TZOut_ = nAttr.create("pointByLength_TZOut", "poblentzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLength_TOut_ = nAttr.create("pointByLength_TOut", "poblentout",
			pointByLength_TXOut_, pointByLength_TYOut_, pointByLength_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointByLength_TOut_));



		lengthRatio_In_ = nAttr.create("lengthRatio_In", "lgtratin", MFnNumericData::kDouble,
			0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(lengthRatio_In_));

		pointByLengthRatio_TXOut_ = nAttr.create("pointByLengthRatio_TXOut", "poblenrtxout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLengthRatio_TYOut_ = nAttr.create("pointByLengthRatio_TYOut", "poblenrtyout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLengthRatio_TZOut_ = nAttr.create("pointByLengthRatio_TZOut", "poblenrtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		pointByLengthRatio_TOut_ = nAttr.create("pointByLengthRatio_TOut", "poblenrtout", 
			pointByLengthRatio_TXOut_, pointByLengthRatio_TYOut_, pointByLengthRatio_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(pointByLengthRatio_TOut_));



		targetPoint_TXIn_ = nAttr.create("targetPoint_TXIn", "tarptxin",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));

		targetPoint_TYIn_ = nAttr.create("targetPoint_TYIn", "tarptyin",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));

		targetPoint_TZIn_ = nAttr.create("targetPoint_TZIn", "tarptzin",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));

		targetPoint_TIn_ = nAttr.create("targetPoint_TIn", "tarptin",
			targetPoint_TXIn_, targetPoint_TYIn_, targetPoint_TZIn_, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(targetPoint_TIn_));



		closestPoint_TXOut_ = nAttr.create("closestPoint_TXOut", "clptxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		closestPoint_TYOut_ = nAttr.create("closestPoint_TYOut", "clptyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		closestPoint_TZOut_ = nAttr.create("closestPoint_TZOut", "clptzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		closestPoint_TOut_ = nAttr.create("closestPoint_TOut", "clptout",
			closestPoint_TXOut_, closestPoint_TYOut_, closestPoint_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(closestPoint_TOut_));



		segmentsCount_Out_ = nAttr.create("segmentsCount_Out", "segcntout",
			MFnNumericData::kInt64,	0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(segmentsCount_Out_));

		segmentIndexByParameter_Out_ = nAttr.create("segmentIndexByParameter_Out", "segidxbpout",
			MFnNumericData::kInt64,	0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByParameter_Out_));

		segmentIndexByParameter_TextOut_ = tAttr.create("segmentIndexByParameter_TextOut", "segidxbptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByParameter_TextOut_));

		segmentIndexByLength_Out_ = nAttr.create("segmentIndexByLength_Out", "segidxblout",
			MFnNumericData::kInt64, 0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByLength_Out_));
		
		segmentIndexByLength_TextOut_ = tAttr.create("segmentIndexByLength_TextOut", "segidxbltout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByLength_TextOut_));

		segmentIndexByLengthRatio_Out_ = nAttr.create("segmentIndexByLengthRatio_Out", "segidxblrout",
			MFnNumericData::kInt64, 0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByLengthRatio_Out_));

		segmentIndexByLengthRatio_TextOut_ = tAttr.create("segmentIndexByLengthRatio_TextOut", "segidxblrtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByLengthRatio_TextOut_));

		segmentIndexByClosestPoint_Out_ = nAttr.create("segmentIndexByClosestPoint_Out", "segidxbcpout",
			MFnNumericData::kInt64, 0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByClosestPoint_Out_));

		segmentIndexByClosestPoint_TextOut_ = tAttr.create("segmentIndexByClosestPoint_TextOut", "segidxbcptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(segmentIndexByClosestPoint_TextOut_));



		parameterByPointIndex_Out_ = nAttr.create("parameterByPointIndex_Out", "parbpidxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(parameterByPointIndex_Out_));

		parameterByPointIndex_TextOut_ = tAttr.create("parameterByPointIndex_TextOut", "parbpidxtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(parameterByPointIndex_TextOut_));

		parameterByLength_Out_ = nAttr.create("parameterByLength_Out", "parblenout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(parameterByLength_Out_));

		parameterByLength_TextOut_ = tAttr.create("parameterByLength_TextOut", "parblentout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(parameterByLength_TextOut_));

		parameterByLengthRatio_Out_ = nAttr.create("parameterByLengthRatio_Out", "parblenrout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(parameterByLengthRatio_Out_));

		parameterByLengthRatio_TextOut_ = tAttr.create("parameterByLengthRatio_TextOut", "parblenrtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(parameterByLengthRatio_TextOut_));

		parameterByClosestPoint_Out_ = nAttr.create("parameterByClosestPoint_Out", "parbclpout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(parameterByClosestPoint_Out_));

		parameterByClosestPoint_TextOut_ = tAttr.create("parameterByClosestPoint_TextOut", "parbclptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(parameterByClosestPoint_TextOut_));



		length_Out_ = nAttr.create("length_Out", "lenout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(length_Out_));

		length_TextOut_ = tAttr.create("length_TextOut", "lentout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(length_TextOut_));

		lengthByPointIndex_Out_ = nAttr.create("lengthByPointIndex_Out", "lenbpidxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(lengthByPointIndex_Out_));

		lengthByPointIndex_TextOut_ = tAttr.create("lengthByPointIndex_TextOut", "lenbpidxtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(lengthByPointIndex_TextOut_));

		lengthByParameter_Out_ = nAttr.create("lengthByParameter_Out", "lenbpout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(lengthByParameter_Out_));

		lengthByParameter_TextOut_ = tAttr.create("lengthByParameter_TextOut", "lenbptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(lengthByParameter_TextOut_));

		lengthByLengthRatio_Out_ = nAttr.create("lengthByLengthRatio_Out", "lenblrout",
			MFnNumericData::kDouble, 0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(lengthByLengthRatio_Out_));

		lengthByLengthRatio_TextOut_ = tAttr.create("lengthByLengthRatio_TextOut", "lenblrtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(lengthByLengthRatio_TextOut_));

		lengthRatioByLength_Out_ = nAttr.create("lengthRatioByLength_Out", "lenrblout",
			MFnNumericData::kDouble, 0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(lengthRatioByLength_Out_));

		lengthRatioByLength_TextOut_ = tAttr.create("lengthRatioByLength_TextOut", "lenrbltout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(lengthRatioByLength_TextOut_));

		lengthByClosestPoint_Out_ = nAttr.create("lengthByClosestPoint_Out", "lenbclpout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(lengthByClosestPoint_Out_));

		lengthByClosestPoint_TextOut_ = tAttr.create("lengthByClosestPoint_TextOut", "lenbclptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(lengthByClosestPoint_TextOut_));


		
		tangenNormalNormalized_In_ = nAttr.create("tangenNormalNormalized_In", "tannornormon", 
			MFnNumericData::kBoolean, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(tangenNormalNormalized_In_));



		tangentByPointIndex_TXOut_ = nAttr.create("tangentByPointIndex_TXOut", "tanbpidxtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByPointIndex_TYOut_ = nAttr.create("tangentByPointIndex_TYOut", "tanbpidxtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByPointIndex_TZOut_ = nAttr.create("tangentByPointIndex_TZOut", "tanbpidxtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByPointIndex_TOut_ = nAttr.create("tangentByPointIndex_TOut", "tanbpidxtout",
			tangentByPointIndex_TXOut_, tangentByPointIndex_TYOut_, tangentByPointIndex_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(tangentByPointIndex_TOut_));



		tangentByParameter_TXOut_ = nAttr.create("tangentByParameter_TXOut", "tanbptxout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByParameter_TYOut_ = nAttr.create("tangentByParameter_TYOut", "tanbptyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByParameter_TZOut_ = nAttr.create("tangentByParameter_TZOut", "tanbptzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByParameter_TOut_ = nAttr.create("tangentByParameter_TOut", "tanbptout", 
			tangentByParameter_TXOut_, tangentByParameter_TYOut_, tangentByParameter_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(tangentByParameter_TOut_));



		tangentByLength_TXOut_ = nAttr.create("tangentByLength_TXOut", "tanbltxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLength_TYOut_ = nAttr.create("tangentByLength_TYOut", "tanbltyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLength_TZOut_ = nAttr.create("tangentByLength_TZOut", "tanbltzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLength_TOut_ = nAttr.create("tangentByLength_TOut", "tanbltout",
			tangentByLength_TXOut_, tangentByLength_TYOut_, tangentByLength_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(tangentByLength_TOut_));



		tangentByLengthRatio_TXOut_ = nAttr.create("tangentByLengthRatio_TXOut", "tanblrtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLengthRatio_TYOut_ = nAttr.create("tangentByLengthRatio_TYOut", "tanblrtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLengthRatio_TZOut_ = nAttr.create("tangentByLengthRatio_TZOut", "tanblrtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByLengthRatio_TOut_ = nAttr.create("tangentByLengthRatio_TOut", "tanblrtout",
			tangentByLengthRatio_TXOut_, tangentByLengthRatio_TYOut_, tangentByLengthRatio_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(tangentByLengthRatio_TOut_));



		tangentByClosestPoint_TXOut_ = nAttr.create("tangentByClosestPoint_TXOut", "tanbcptxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByClosestPoint_TYOut_ = nAttr.create("tangentByClosestPoint_TYOut", "tanbcptyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByClosestPoint_TZOut_ = nAttr.create("tangentByClosestPoint_TZOut", "tanbcptzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		tangentByClosestPoint_TOut_ = nAttr.create("tangentByClosestPoint_TOut", "tanbcptout",
			tangentByClosestPoint_TXOut_, tangentByClosestPoint_TYOut_, tangentByClosestPoint_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(tangentByClosestPoint_TOut_));



		normalByPointIndex_TXOut_ = nAttr.create("normalByPointIndex_TXOut", "norbpidxtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByPointIndex_TYOut_ = nAttr.create("normalByPointIndex_TYOut", "norbpidxtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByPointIndex_TZOut_ = nAttr.create("normalByPointIndex_TZOut", "norbpidxtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByPointIndex_TOut_ = nAttr.create("normalByPointIndex_TOut", "norbpidxtout",
			normalByPointIndex_TXOut_, normalByPointIndex_TYOut_, normalByPointIndex_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(normalByPointIndex_TOut_));



		normalByParameter_TXOut_ = nAttr.create("normalByParameter_TXOut", "norbptxout", 
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByParameter_TYOut_ = nAttr.create("normalByParameter_TYOut", "norbptyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByParameter_TZOut_ = nAttr.create("normalByParameter_TZOut", "norbptzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByParameter_TOut_ = nAttr.create("normalByParameter_TOut", "norbptout", 
			normalByParameter_TXOut_, normalByParameter_TYOut_,	normalByParameter_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(normalByParameter_TOut_));



		normalByLength_TXOut_ = nAttr.create("normalByLength_TXOut", "norbltxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLength_TYOut_ = nAttr.create("normalByLength_TYOut", "norbltyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLength_TZOut_ = nAttr.create("normalByLength_TZOut", "norbltzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLength_TOut_ = nAttr.create("normalByLength_TOut", "norbltout",
			normalByLength_TXOut_, normalByLength_TYOut_, normalByLength_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(normalByLength_TOut_));



		normalByLengthRatio_TXOut_ = nAttr.create("normalByLengthRatio_TXOut", "norblrtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLengthRatio_TYOut_ = nAttr.create("normalByLengthRatio_TYOut", "norblrtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLengthRatio_TZOut_ = nAttr.create("normalByLengthRatio_TZOut", "norblrtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByLengthRatio_TOut_ = nAttr.create("normalByLengthRatio_TOut", "norblrtout",
			normalByLengthRatio_TXOut_, normalByLengthRatio_TYOut_, normalByLengthRatio_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(normalByLengthRatio_TOut_));



		normalByClosestPoint_TXOut_ = nAttr.create("normalByClosestPoint_TXOut", "norbcptxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByClosestPoint_TYOut_ = nAttr.create("normalByClosestPoint_TYOut", "norbcptyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByClosestPoint_TZOut_ = nAttr.create("normalByClosestPoint_TZOut", "norbcptzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		normalByClosestPoint_TOut_ = nAttr.create("normalByClosestPoint_TOut", "norbcptout",
			normalByClosestPoint_TXOut_, normalByClosestPoint_TYOut_, normalByClosestPoint_TZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(normalByClosestPoint_TOut_));



		curvatureByPointIndex_Out_ = nAttr.create("curvatureByPointIndex_Out", "curvbpidxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(curvatureByPointIndex_Out_));

		curvatureByPointIndex_TextOut_ = tAttr.create("curvatureByPointIndex_TextOut", "curvbpidxtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(curvatureByPointIndex_TextOut_));

		curvatureByParameter_Out_ = nAttr.create("curvatureByParameter_Out", "curvbpout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(curvatureByParameter_Out_));

		curvatureByParameter_TextOut_ = tAttr.create("curvatureByParameter_TextOut", "curvbptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(curvatureByParameter_TextOut_));

		curvatureByLength_Out_ = nAttr.create("curvatureByLength_Out", "curvblout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(curvatureByLength_Out_));

		curvatureByLength_TextOut_ = tAttr.create("curvatureByLength_TextOut", "curvbltout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(curvatureByLength_TextOut_));

		curvatureByLengthRatio_Out_ = nAttr.create("curvatureByLengthRatio_Out", "curvblrout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(curvatureByLengthRatio_Out_));
		
		curvatureByLengthRatio_TextOut_ = tAttr.create("curvatureByLengthRatio_TextOut", "curvblrtout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(curvatureByLengthRatio_TextOut_));

		curvatureByClosestPoint_Out_ = nAttr.create("curvatureByClosestPoint_Out", "curvbcpout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(curvatureByClosestPoint_Out_));
		
		curvatureByClosestPoint_TextOut_ = tAttr.create("curvatureByClosestPoint_TextOut", "curvbcptout",
			MFnData::kString, MObject::kNullObj, &st);
		checkrst(st);
		checkrst(tAttr.setWritable(false));
		checkrst(addAttribute(curvatureByClosestPoint_TextOut_));



		basisByPointIndex_TanTXOut_ = nAttr.create("basisByPointIndex_TanTXOut", "basbypidxttxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_TanTYOut_ = nAttr.create("basisByPointIndex_TanTYOut", "basbypidxttyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_TanTZOut_ = nAttr.create("basisByPointIndex_TanTZOut", "basbypidxttzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_TanTOut_ = nAttr.create("basisByPointIndex_TanTOut", "basbypidxttout",
			basisByPointIndex_TanTXOut_, basisByPointIndex_TanTYOut_, basisByPointIndex_TanTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByPointIndex_TanTOut_));



		basisByPointIndex_BinTXOut_ = nAttr.create("basisByPointIndex_BinTXOut", "basbypidxbtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_BinTYOut_ = nAttr.create("basisByPointIndex_BinTYOut", "basbypidxbtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_BinTZOut_ = nAttr.create("basisByPointIndex_BinTZOut", "basbypidxbtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_BinTOut_ = nAttr.create("basisByPointIndex_BinTOut", "basbypidxbtout",
			basisByPointIndex_BinTXOut_, basisByPointIndex_BinTYOut_, basisByPointIndex_BinTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByPointIndex_BinTOut_));



		basisByPointIndex_NorTXOut_ = nAttr.create("basisByPointIndex_NorTXOut", "basbypidxntxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_NorTYOut_ = nAttr.create("basisByPointIndex_NorTYOut", "basbypidxntyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_NorTZOut_ = nAttr.create("basisByPointIndex_NorTZOut", "basbypidxntzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByPointIndex_NorTOut_ = nAttr.create("basisByPointIndex_NorTOut", "basbypidxntout",
			basisByPointIndex_NorTXOut_, basisByPointIndex_NorTYOut_, basisByPointIndex_NorTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByPointIndex_NorTOut_));



		basisByParameter_TanTXOut_ = nAttr.create("basisByParameter_TanTXOut", "basbypttxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_TanTYOut_ = nAttr.create("basisByParameter_TanTYOut", "basbypttyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_TanTZOut_ = nAttr.create("basisByParameter_TanTZOut", "basbypttzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_TanTOut_ = nAttr.create("basisByParameter_TanTOut", "basbypttout",
			basisByParameter_TanTXOut_, basisByParameter_TanTYOut_, basisByParameter_TanTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByParameter_TanTOut_));



		basisByParameter_BinTXOut_ = nAttr.create("basisByParameter_BinTXOut", "basbypbtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_BinTYOut_ = nAttr.create("basisByParameter_BinTYOut", "basbypbtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_BinTZOut_ = nAttr.create("basisByParameter_BinTZOut", "basbypbtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_BinTOut_ = nAttr.create("basisByParameter_BinTOut", "basbypbtout",
			basisByParameter_BinTXOut_, basisByParameter_BinTYOut_, basisByParameter_BinTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByParameter_BinTOut_));



		basisByParameter_NorTXOut_ = nAttr.create("basisByParameter_NorTXOut", "basbypntxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_NorTYOut_ = nAttr.create("basisByParameter_NorTYOut", "basbypntyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_NorTZOut_ = nAttr.create("basisByParameter_NorTZOut", "basbypntzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByParameter_NorTOut_ = nAttr.create("basisByParameter_NorTOut", "basbypntout",
			basisByParameter_NorTXOut_, basisByParameter_NorTYOut_, basisByParameter_NorTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByParameter_NorTOut_));



		basisByLength_TanTXOut_ = nAttr.create("basisByLength_TanTXOut", "basbylttxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_TanTYOut_ = nAttr.create("basisByLength_TanTYOut", "basbylttyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_TanTZOut_ = nAttr.create("basisByLength_TanTZOut", "basbylttzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_TanTOut_ = nAttr.create("basisByLength_TanTOut", "basbylttout",
			basisByLength_TanTXOut_, basisByLength_TanTYOut_, basisByLength_TanTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLength_TanTOut_));



		basisByLength_BinTXOut_ = nAttr.create("basisByLength_BinTXOut", "basbylbtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_BinTYOut_ = nAttr.create("basisByLength_BinTYOut", "basbylbtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_BinTZOut_ = nAttr.create("basisByLength_BinTZOut", "basbylbtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_BinTOut_ = nAttr.create("basisByLength_BinTOut", "basbylbtout",
			basisByLength_BinTXOut_, basisByLength_BinTYOut_, basisByLength_BinTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLength_BinTOut_));



		basisByLength_NorTXOut_ = nAttr.create("basisByLength_NorTXOut", "basbylntxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_NorTYOut_ = nAttr.create("basisByLength_NorTYOut", "basbylntyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_NorTZOut_ = nAttr.create("basisByLength_NorTZOut", "basbylntzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLength_NorTOut_ = nAttr.create("basisByLength_NorTOut", "basbylntout",
			basisByLength_NorTXOut_, basisByLength_NorTYOut_, basisByLength_NorTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLength_NorTOut_));



		basisByLengthRatio_TanTXOut_ = nAttr.create("basisByLengthRatio_TanTXOut", "basbylrttxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_TanTYOut_ = nAttr.create("basisByLengthRatio_TanTYOut", "basbylrttyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_TanTZOut_ = nAttr.create("basisByLengthRatio_TanTZOut", "basbylrttzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_TanTOut_ = nAttr.create("basisByLengthRatio_TanTOut", "basbylrttout",
			basisByLengthRatio_TanTXOut_, basisByLengthRatio_TanTYOut_, basisByLengthRatio_TanTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLengthRatio_TanTOut_));



		basisByLengthRatio_BinTXOut_ = nAttr.create("basisByLengthRatio_BinTXOut", "basbylrbtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_BinTYOut_ = nAttr.create("basisByLengthRatio_BinTYOut", "basbylrbtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_BinTZOut_ = nAttr.create("basisByLengthRatio_BinTZOut", "basbylrbtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_BinTOut_ = nAttr.create("basisByLengthRatio_BinTOut", "basbylrbtout",
			basisByLengthRatio_BinTXOut_, basisByLengthRatio_BinTYOut_, basisByLengthRatio_BinTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLengthRatio_BinTOut_));



		basisByLengthRatio_NorTXOut_ = nAttr.create("basisByLengthRatio_NorTXOut", "basbylrntxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_NorTYOut_ = nAttr.create("basisByLengthRatio_NorTYOut", "basbylrntyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_NorTZOut_ = nAttr.create("basisByLengthRatio_NorTZOut", "basbylrntzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByLengthRatio_NorTOut_ = nAttr.create("basisByLengthRatio_NorTOut", "basbylrntout",
			basisByLengthRatio_NorTXOut_, basisByLengthRatio_NorTYOut_, basisByLengthRatio_NorTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByLengthRatio_NorTOut_));



		basisByClosestPoint_TanTXOut_ = nAttr.create("basisByClosestPoint_TanTXOut", "basbycpttxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_TanTYOut_ = nAttr.create("basisByClosestPoint_TanTYOut", "basbycpttyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_TanTZOut_ = nAttr.create("basisByClosestPoint_TanTZOut", "basbycpttzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_TanTOut_ = nAttr.create("basisByClosestPoint_TanTOut", "basbycpttout",
			basisByClosestPoint_TanTXOut_, basisByClosestPoint_TanTYOut_, basisByClosestPoint_TanTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByClosestPoint_TanTOut_));



		basisByClosestPoint_BinTXOut_ = nAttr.create("basisByClosestPoint_BinTXOut", "basbycpbtxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_BinTYOut_ = nAttr.create("basisByClosestPoint_BinTYOut", "basbycpbtyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_BinTZOut_ = nAttr.create("basisByClosestPoint_BinTZOut", "basbycpbtzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_BinTOut_ = nAttr.create("basisByClosestPoint_BinTOut", "basbycpbtout",
			basisByClosestPoint_BinTXOut_, basisByClosestPoint_BinTYOut_, basisByClosestPoint_BinTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByClosestPoint_BinTOut_));



		basisByClosestPoint_NorTXOut_ = nAttr.create("basisByClosestPoint_NorTXOut", "basbycpntxout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_NorTYOut_ = nAttr.create("basisByClosestPoint_NorTYOut", "basbycpntyout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_NorTZOut_ = nAttr.create("basisByClosestPoint_NorTZOut", "basbycpntzout",
			MFnNumericData::kDouble, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));

		basisByClosestPoint_NorTOut_ = nAttr.create("basisByClosestPoint_NorTOut", "basbycpntout",
			basisByClosestPoint_NorTXOut_, basisByClosestPoint_NorTYOut_, basisByClosestPoint_NorTZOut_, &st);
		checkrst(st);
		checkrst(nAttr.setWritable(false));
		checkrst(addAttribute(basisByClosestPoint_NorTOut_));



		adaptiveeBasisesFrameOrientation_In_ = eAttr.create("adaptiveeBasisesFrameOrientation_In", 
			"adbasfrorin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("ParallelTransport", 0));
		checkrst(eAttr.addField("WorldUp", 1));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(adaptiveeBasisesFrameOrientation_In_));

		adaptiveeBasisesUseWorldUpSpline_In_ = nAttr.create("adaptiveeBasisesUseWorldUpSpline_In",
			"adbasuwuspin", MFnNumericData::kBoolean, 0.0, &st);
		checkrst(st);
		checkrst(nAttr.setReadable(false));
		checkrst(addAttribute(adaptiveeBasisesUseWorldUpSpline_In_));

		adaptiveeBasisesWorldUpOrientation_In_ = eAttr.create("adaptiveeBasisesWorldUpOrientation_In",
			"adbaswuporin", 0, &st);
		checkrst(st);
		checkrst(eAttr.addField("tParam", 0));
		checkrst(eAttr.addField("ClosestPoint", 1));
		checkrst(eAttr.setReadable(false));
		checkrst(addAttribute(adaptiveeBasisesWorldUpOrientation_In_));

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::compute(const MPlug& plug, MDataBlock& data) {
		MStatus st;
		
		const auto isChild = plug.isChild(&st);
		checkrst(st);

		if (isChild) {
			const auto parent = plug.parent(&st);
			checkrst(st);

			if (parent == pointByPointIndex_TOut_) {
				checkout(update_pointByPointIndex_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == pointByParameter_TOut_) {
				checkout(update_pointByParameter_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == pointByLength_TOut_) {
				checkout(update_pointByLength_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == pointByLengthRatio_TOut_) {
				checkout(update_pointByLengthRatio_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == closestPoint_TOut_) {
				checkout(update_closestPoint_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == tangentByPointIndex_TOut_) {
				checkout(update_tangentByPointIndex_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == tangentByParameter_TOut_) {
				checkout(update_tangentByParameter_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == tangentByLength_TOut_) {
				checkout(update_tangentByLength_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == tangentByLengthRatio_TOut_) {
				checkout(update_tangentByLengthRatio_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == tangentByClosestPoint_TOut_) {
				checkout(update_tangentByClosestPoint_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == normalByPointIndex_TOut_) {
				checkout(update_normalByPointIndex_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == normalByParameter_TOut_) {
				checkout(update_normalByParameter_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == normalByLength_TOut_) {
				checkout(update_normalByLength_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == normalByLengthRatio_TOut_) {
				checkout(update_normalByLengthRatio_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == normalByClosestPoint_TOut_) {
				checkout(update_normalByClosestPoint_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == basisByPointIndex_TanTOut_ ||
				parent == basisByPointIndex_BinTOut_ ||
				parent == basisByPointIndex_NorTOut_)
			{
				checkout(update_basisByPointIndex_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == basisByParameter_TanTOut_ ||
				parent == basisByParameter_BinTOut_ ||
				parent == basisByParameter_NorTOut_)
			{
				checkout(update_basisByParameter_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == basisByLength_TanTOut_ ||
				parent == basisByLength_BinTOut_ ||
				parent == basisByLength_NorTOut_)
			{
				checkout(update_basisByLength_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == basisByLengthRatio_TanTOut_ ||
				parent == basisByLengthRatio_BinTOut_ ||
				parent == basisByLengthRatio_NorTOut_)
			{
				checkout(update_basisByLengthRatio_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (parent == basisByClosestPoint_TanTOut_ ||
				parent == basisByClosestPoint_BinTOut_ ||
				parent == basisByClosestPoint_NorTOut_)
			{
				checkout(update_basisByClosestPoint_TOut_(data));
				return MStatus::kSuccess;
			}
		}
		else {
			if (plug == boundary_TextOut_) {
				checkout(update_boundary(data));
				return MStatus::kSuccess;
			}
			else if (plug == pointsCount_Out_ ||
				plug == pointsCount_TextOut_)
			{
				checkout(update_pointsCount_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == totalBoundingBox_Out_) {
				checkout(update_setPoints(data));

				checkout(update_pushPointFront(data));
				checkout(update_pushPointBack(data));

				checkout(update_insertPointBeforePointIndex(data));
				checkout(update_insertPointAfterPointIndex(data));
				checkout(update_insertPointAtParameter(data));
				checkout(update_insertPointAtLength(data));
				checkout(update_insertPointAtLengthRatio(data));
				checkout(update_insertPointAtClosestPoint(data));
				checkout(update_insertPointAtSegmentIndex(data));

				checkout(update_replacePoint(data));
				checkout(update_removePoint(data));

				checkout(update_reverse(data));

				checkout(update_setBoundary(data));
				
				checkout(update_points(data));
				checkout(update_pointsView(data));
				
				checkout(update_boundingBoxes(data));
				checkout(update_totalBoundingBox_Out_(data));
				checkout(update_segmentBoundingBox_Out_(data));

				checkout(update_adaptiveSample(data));
				checkout(update_adaptiveBasises(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentBoundingBox_Out_) {
				checkout(update_segmentBoundingBox_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == pointIndexByParameter_Out_ ||
				plug == pointIndexByParameter_TextOut_)
			{
				checkout(update_pointIndexByParameter_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == pointIndexByLength_Out_ ||
				plug == pointIndexByLength_TextOut_)
			{
				checkout(update_pointIndexByLength_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == pointIndexByLengthRatio_Out_ ||
				plug == pointIndexByLengthRatio_TextOut_) 
			{
				checkout(update_pointIndexByLengthRatio_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == pointIndexByClosestPoint_Out_ ||
				plug == pointIndexByClosestPoint_TextOut_)
			{
				checkout(update_pointIndexByClosestPoint_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentsCount_Out_) {
				checkout(update_segmentsCount_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentIndexByParameter_Out_ ||
				plug == segmentIndexByParameter_TextOut_) 
			{
				checkout(update_segmentIndexByParameter_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentIndexByLength_Out_ ||
				plug == segmentIndexByLength_TextOut_) 
			{
				checkout(update_segmentIndexByLength_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentIndexByLengthRatio_Out_ ||
				plug == segmentIndexByLengthRatio_TextOut_) 
			{
				checkout(update_segmentIndexByLengthRatio_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == segmentIndexByClosestPoint_Out_ ||
				plug == segmentIndexByClosestPoint_TextOut_) 
			{
				checkout(update_segmentIndexByClosestPoint_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == parameterByPointIndex_Out_ ||
				plug == parameterByPointIndex_TextOut_)
			{
				checkout(update_parameterByPointIndex_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == parameterByLength_Out_ ||
				plug == parameterByLength_TextOut_)
			{
				checkout(update_parameterByLength_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == parameterByLengthRatio_Out_ ||
				plug == parameterByLengthRatio_TextOut_)
			{
				checkout(update_parameterByLengthRatio_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == parameterByClosestPoint_Out_ ||
				plug == parameterByClosestPoint_TextOut_) 
			{
				checkout(update_parameterByClosestPoint_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == length_Out_ ||
				plug == length_TextOut_) 
			{
				checkout(update_length_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == lengthByPointIndex_Out_ ||
				plug == lengthByPointIndex_TextOut_)
			{
				checkout(update_lengthByPointIndex_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == lengthByParameter_Out_ ||
				plug == lengthByParameter_TextOut_) 
			{
				checkout(update_lengthByParameter_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == lengthByLengthRatio_Out_ ||
				plug == lengthByLengthRatio_TextOut_) 
			{
				checkout(update_lengthByLengthRatio_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == lengthRatioByLength_Out_ ||
				plug == lengthRatioByLength_TextOut_) 
			{
				checkout(update_lengthRatioByLength_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == lengthByClosestPoint_Out_ ||
				plug == lengthByClosestPoint_TextOut_) 
			{
				checkout(update_lengthByClosestPoint_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == curvatureByPointIndex_Out_ ||
				plug == curvatureByPointIndex_TextOut_)
			{
				checkout(update_curvatureByPointIndex_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == curvatureByParameter_Out_ ||
				plug == curvatureByParameter_TextOut_)
			{
				checkout(update_curvatureByParameter_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == curvatureByLength_Out_ ||
				plug == curvatureByLength_TextOut_) 
			{
				checkout(update_curvatureByLength_Out_(data));
				return MStatus::kSuccess;
			}
			else if (plug == curvatureByLengthRatio_Out_ ||
				plug == curvatureByLengthRatio_TextOut_) 
			{
				checkout(update_curvatureByLengthRatio_TOut_(data));
				return MStatus::kSuccess;
			}
			else if (plug == curvatureByClosestPoint_Out_ ||
				plug == curvatureByClosestPoint_TextOut_)
			{
				checkout(update_curvatureByClosestPoint_TOut_(data));
				return MStatus::kSuccess;
			}
		}

		return MStatus::kUnknownParameter;
	}

	MStatus CatmullRom::setDependentsDirty(const MPlug& plug, MPlugArray& plugArray) {
		MStatus st;

		const auto self = thisMObject();

		const auto isChild = plug.isChild(&st);
		checkrst(st);

		if (isChild) {
			const auto parent = plug.parent(&st);
			checkrst(st);

			if (parent == targetPoint_TIn_) {
				plugArray.append(MPlug{ self, totalBoundingBox_Out_ });

				plugArray.append(MPlug{ self, pointIndexByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, pointIndexByClosestPoint_TextOut_ });

				plugArray.append(MPlug{ self, segmentIndexByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, closestPoint_TXOut_ });
				plugArray.append(MPlug{ self, closestPoint_TYOut_ });
				plugArray.append(MPlug{ self, closestPoint_TZOut_ });
				plugArray.append(MPlug{ self, closestPoint_TOut_ });

				plugArray.append(MPlug{ self, parameterByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, parameterByClosestPoint_TextOut_ });

				plugArray.append(MPlug{ self, lengthByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, lengthByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, tangentByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TOut_ });

				plugArray.append(MPlug{ self, normalByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TOut_ });

				plugArray.append(MPlug{ self, curvatureByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, curvatureByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTOut_ });

				plugArray.append(MPlug{ self, basisByClosestPoint_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTOut_ });

				plugArray.append(MPlug{ self, basisByClosestPoint_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTOut_ });

				return MStatus::kSuccess;
			}
		}
		else {
			if (plug == curve_In_ || plug == worldUpCurve_In_) {
				setPoints_State_ = true;
			}
			else if (plug == pushPointFront_In_) {
				pushPointFront_State_ = true;
			}
			else if (plug == pushPointBack_In_) {
				pushPointBack_State_ = true;
			}
			else if (plug == insertPointBeforePointIndex_In_) {
				insertPointBeforePointIndex_State_ = true;
			}
			else if (plug == insertPointAfterPointIndex_In_) {
				insertPointAfterPointIndex_State_ = true;
			}
			else if (plug == insertPointAtParameter_In_) {
				insertPointAtParameter_State_ = true;
			}
			else if (plug == insertPointAtLength_In_) {
				insertPointAtLength_State_ = true;
			}
			else if (plug == insertPointAtLengthRatio_In_) {
				insertPointAtLengthRatio_State_ = true;
			}
			else if (plug == insertPointAtClosestPoint_In_) {
				insertPointAtClosestPoint_State_ = true;
			}
			else if (plug == insertPointAtSegmentIndex_In_) {
				insertPointAtSegmentIndex_State_ = true;
			}
			else if (plug == replacePoint_In_) {
				replacePoint_State_ = true;
			}
			else if (plug == removePoint_In_) {
				removePoint_State_ = true;
			}
			else if (plug == reverse_In_) {
				reverse_State_ = true;
			}
			else if (plug == setBoundary_In_) {
				setBoundary_State_ = true;
			}

			if (plug == curve_In_ ||
				plug == worldUpCurve_In_ ||
				plug == pushPointFront_In_ ||
				plug == pushPointBack_In_ ||
				plug == insertPointBeforePointIndex_In_ ||
				plug == insertPointAfterPointIndex_In_ ||
				plug == insertPointAtParameter_In_ ||
				plug == insertPointAtLength_In_ ||
				plug == insertPointAtLengthRatio_In_ ||
				plug == insertPointAtClosestPoint_In_ ||
				plug == insertPointAtSegmentIndex_In_ ||
				plug == replacePoint_In_ ||
				plug == removePoint_In_ ||
				plug == reverse_In_ ||
				plug == setBoundary_In_ ||
				plug == adaptiveSampleTolerance_In_ ||
				plug == adaptiveSampleUseCameraPos_In_ ||
				plug == adaptiveSampleReferenceDistance_In_ ||
				plug == adaptiveSampleMinDistance_In_ ||
				plug == adaptiveSampleMaxDistance_In_ ||
				plug == adaptiveeBasisesFrameOrientation_In_ ||
				plug == adaptiveeBasisesUseWorldUpSpline_In_ ||
				plug == adaptiveeBasisesWorldUpOrientation_In_)
			{
				plugArray.append(MPlug{ self, boundary_TextOut_ });

				plugArray.append(MPlug{ self, pointsCount_Out_ });
				plugArray.append(MPlug{ self, pointsCount_TextOut_ });
				
				plugArray.append(MPlug{ self, totalBoundingBox_Out_ });
				plugArray.append(MPlug{ self, segmentBoundingBox_Out_ });

				plugArray.append(MPlug{ self, pointIndexByParameter_Out_ });
				plugArray.append(MPlug{ self, pointIndexByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, pointIndexByLength_Out_ });
				plugArray.append(MPlug{ self, pointIndexByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, pointIndexByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, pointIndexByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, pointIndexByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, pointIndexByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, pointByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, pointByParameter_TXOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TYOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TZOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TOut_ });

				plugArray.append(MPlug{ self, pointByLength_TXOut_ });
				plugArray.append(MPlug{ self, pointByLength_TYOut_ });
				plugArray.append(MPlug{ self, pointByLength_TZOut_ });
				plugArray.append(MPlug{ self, pointByLength_TOut_ });

				plugArray.append(MPlug{ self, pointByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, closestPoint_TXOut_ });
				plugArray.append(MPlug{ self, closestPoint_TYOut_ });
				plugArray.append(MPlug{ self, closestPoint_TZOut_ });
				plugArray.append(MPlug{ self, closestPoint_TOut_ });

				plugArray.append(MPlug{ self, segmentsCount_Out_ });

				plugArray.append(MPlug{ self, segmentIndexByParameter_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, segmentIndexByLength_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByLength_TextOut_ });

				plugArray.append(MPlug{ self, segmentIndexByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, segmentIndexByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, parameterByPointIndex_Out_ });
				plugArray.append(MPlug{ self, parameterByPointIndex_TextOut_ });
				
				plugArray.append(MPlug{ self, parameterByLength_Out_ });
				plugArray.append(MPlug{ self, parameterByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, parameterByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, parameterByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, parameterByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, parameterByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, length_Out_ });
				plugArray.append(MPlug{ self, length_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByPointIndex_Out_ });
				plugArray.append(MPlug{ self, lengthByPointIndex_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByParameter_Out_ });
				plugArray.append(MPlug{ self, lengthByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, lengthByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthRatioByLength_Out_ });
				plugArray.append(MPlug{ self, lengthRatioByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, lengthByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, tangentByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, tangentByParameter_TXOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TYOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TZOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TOut_ });

				plugArray.append(MPlug{ self, tangentByLength_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TOut_ });

				plugArray.append(MPlug{ self, tangentByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, tangentByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TOut_ });

				plugArray.append(MPlug{ self, normalByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, normalByParameter_TXOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TYOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TZOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TOut_ });

				plugArray.append(MPlug{ self, normalByLength_TXOut_ });
				plugArray.append(MPlug{ self, normalByLength_TYOut_ });
				plugArray.append(MPlug{ self, normalByLength_TZOut_ });
				plugArray.append(MPlug{ self, normalByLength_TOut_ });

				plugArray.append(MPlug{ self, normalByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, normalByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TOut_ });

				plugArray.append(MPlug{ self, curvatureByPointIndex_Out_ });
				plugArray.append(MPlug{ self, curvatureByPointIndex_TextOut_ });

				plugArray.append(MPlug{ self, curvatureByParameter_Out_ });
				plugArray.append(MPlug{ self, curvatureByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, curvatureByLength_Out_ });
				plugArray.append(MPlug{ self, curvatureByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, curvatureByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, curvatureByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, curvatureByClosestPoint_Out_ });
				plugArray.append(MPlug{ self, curvatureByClosestPoint_TextOut_ });
				
				plugArray.append(MPlug{ self, basisByPointIndex_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTOut_ });

				plugArray.append(MPlug{ self, basisByPointIndex_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTOut_ });

				plugArray.append(MPlug{ self, basisByPointIndex_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTOut_ });

				plugArray.append(MPlug{ self, basisByParameter_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTOut_ });

				plugArray.append(MPlug{ self, basisByParameter_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTOut_ });

				plugArray.append(MPlug{ self, basisByParameter_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTOut_ });

				plugArray.append(MPlug{ self, basisByLength_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTOut_ });

				plugArray.append(MPlug{ self, basisByLength_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTOut_ });

				plugArray.append(MPlug{ self, basisByLength_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTOut_ });

				plugArray.append(MPlug{ self, basisByLengthRatio_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTOut_ });

				plugArray.append(MPlug{ self, basisByLengthRatio_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTOut_ });

				plugArray.append(MPlug{ self, basisByLengthRatio_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTOut_ });

				plugArray.append(MPlug{ self, basisByClosestPoint_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_TanTOut_ });

				plugArray.append(MPlug{ self, basisByClosestPoint_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_BinTOut_ });

				plugArray.append(MPlug{ self, basisByClosestPoint_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByClosestPoint_NorTOut_ });
				
				return MStatus::kSuccess;
			}
			else if (plug == segmentBoundingBox_In_) {
				plugArray.append(MPlug{ self, segmentBoundingBox_Out_ });
				return MStatus::kSuccess;
			}
			else if (plug == pointIndex_In_) {
				plugArray.append(MPlug{ self, pointByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, pointByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, parameterByPointIndex_Out_ });
				plugArray.append(MPlug{ self, parameterByPointIndex_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByPointIndex_Out_ });
				plugArray.append(MPlug{ self, lengthByPointIndex_TextOut_ });
				
				plugArray.append(MPlug{ self, tangentByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, normalByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, normalByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, curvatureByPointIndex_Out_ });
				plugArray.append(MPlug{ self, curvatureByPointIndex_TextOut_ });

				plugArray.append(MPlug{ self, basisByPointIndex_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_TanTOut_ });

				plugArray.append(MPlug{ self, basisByPointIndex_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_BinTOut_ });

				plugArray.append(MPlug{ self, basisByPointIndex_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByPointIndex_NorTOut_ });

				return MStatus::kSuccess;
			}
			else if (plug == tParam_In_) {
				plugArray.append(MPlug{ self, pointIndexByParameter_Out_ });
				plugArray.append(MPlug{ self, pointIndexByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, pointByParameter_TXOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TYOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TZOut_ });
				plugArray.append(MPlug{ self, pointByParameter_TOut_ });

				plugArray.append(MPlug{ self, segmentIndexByParameter_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, lengthByParameter_Out_ });
				plugArray.append(MPlug{ self, lengthByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, tangentByParameter_TXOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TYOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TZOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TOut_ });

				plugArray.append(MPlug{ self, normalByParameter_TXOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TYOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TZOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TOut_ });

				plugArray.append(MPlug{ self, curvatureByParameter_Out_ });
				plugArray.append(MPlug{ self, curvatureByParameter_TextOut_ });
				
				plugArray.append(MPlug{ self, basisByParameter_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_TanTOut_ });

				plugArray.append(MPlug{ self, basisByParameter_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_BinTOut_ });

				plugArray.append(MPlug{ self, basisByParameter_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByParameter_NorTOut_ });
				
				return MStatus::kSuccess;
			}
			else if (plug == length_In_) {
				plugArray.append(MPlug{ self, pointIndexByLength_Out_ });
				plugArray.append(MPlug{ self, pointIndexByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, pointByLength_TXOut_ });
				plugArray.append(MPlug{ self, pointByLength_TYOut_ });
				plugArray.append(MPlug{ self, pointByLength_TZOut_ });
				plugArray.append(MPlug{ self, pointByLength_TOut_ });

				plugArray.append(MPlug{ self, segmentIndexByLength_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByLength_TextOut_ });

				plugArray.append(MPlug{ self, parameterByLength_Out_ });
				plugArray.append(MPlug{ self, parameterByLength_TextOut_ });

				plugArray.append(MPlug{ self, lengthRatioByLength_Out_ });
				plugArray.append(MPlug{ self, lengthRatioByLength_TextOut_ });

				plugArray.append(MPlug{ self, tangentByLength_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TOut_ });

				plugArray.append(MPlug{ self, normalByLength_TXOut_ });
				plugArray.append(MPlug{ self, normalByLength_TYOut_ });
				plugArray.append(MPlug{ self, normalByLength_TZOut_ });
				plugArray.append(MPlug{ self, normalByLength_TOut_ });

				plugArray.append(MPlug{ self, curvatureByLength_Out_ });
				plugArray.append(MPlug{ self, curvatureByLength_TextOut_ });
				
				plugArray.append(MPlug{ self, basisByLength_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_TanTOut_ });

				plugArray.append(MPlug{ self, basisByLength_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_BinTOut_ });

				plugArray.append(MPlug{ self, basisByLength_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByLength_NorTOut_ });
				
				return MStatus::kSuccess;
			}
			else if (plug == lengthRatio_In_) {
				plugArray.append(MPlug{ self, pointIndexByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, pointIndexByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, pointByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, pointByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, segmentIndexByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, segmentIndexByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, parameterByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, parameterByLengthRatio_TextOut_ });

				plugArray.append(MPlug{ self, lengthByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, lengthByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, tangentByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, normalByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, curvatureByLengthRatio_Out_ });
				plugArray.append(MPlug{ self, curvatureByLengthRatio_TextOut_ });
				
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_TanTOut_ });

				plugArray.append(MPlug{ self, basisByLengthRatio_BinTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_BinTOut_ });

				plugArray.append(MPlug{ self, basisByLengthRatio_NorTXOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTYOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTZOut_ });
				plugArray.append(MPlug{ self, basisByLengthRatio_NorTOut_ });

				return MStatus::kSuccess;
			}
			else if (plug == tangenNormalNormalized_In_) {
				plugArray.append(MPlug{ self, tangentByPointIndex_TXOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TYOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TZOut_ });
				plugArray.append(MPlug{ self, tangentByPointIndex_TOut_ });

				plugArray.append(MPlug{ self, tangentByParameter_TXOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TYOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TZOut_ });
				plugArray.append(MPlug{ self, tangentByParameter_TOut_ });

				plugArray.append(MPlug{ self, tangentByLength_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLength_TOut_ });

				plugArray.append(MPlug{ self, tangentByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, tangentByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, tangentByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, tangentByClosestPoint_TOut_ });

				plugArray.append(MPlug{ self, normalByParameter_TXOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TYOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TZOut_ });
				plugArray.append(MPlug{ self, normalByParameter_TOut_ });

				plugArray.append(MPlug{ self, normalByLength_TXOut_ });
				plugArray.append(MPlug{ self, normalByLength_TYOut_ });
				plugArray.append(MPlug{ self, normalByLength_TZOut_ });
				plugArray.append(MPlug{ self, normalByLength_TOut_ });

				plugArray.append(MPlug{ self, normalByLengthRatio_TXOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TYOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TZOut_ });
				plugArray.append(MPlug{ self, normalByLengthRatio_TOut_ });

				plugArray.append(MPlug{ self, normalByClosestPoint_TXOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TYOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TZOut_ });
				plugArray.append(MPlug{ self, normalByClosestPoint_TOut_ });

				return MStatus::kSuccess;
			}
		}

		return MPxNode::setDependentsDirty(plug, plugArray);
	}

	MStatus CatmullRom::update_setPoints(MDataBlock& data)& {
		if (!setPoints_State_) {
			return MStatus::kSuccess;
		}

		setPoints_State_ = false;

		MStatus st;

		{
			const auto input = data.inputValue(curve_In_, &st);
			checkrst(st);
			const auto curve = input.asNurbsCurve();

			checkrst(curveFn_.setObject(curve));

			MPointArray cvs;
			checkrst(curveFn_.getCVs(cvs, MSpace::kWorld));

			std::vector<Cgr::Point3D> points;

			for (const auto& cv : cvs) {
				points.emplace_back(cv.x, cv.y, cv.z);
			}

			const auto boundary = spline_.boundary();

			const auto splineSt = boundary.has_value() ?
				spline_.setPoints(points, *boundary) :
				spline_.setPoints(points, Cgr::CatmullRomSpline::Boundary::Opened);

			if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
				return MStatus::kFailure;
			}

			const auto params = spline_.params();
			const auto paramLengthPoints = spline_.paramLengthPoints();
		}

		{
			const auto input = data.inputValue(worldUpCurve_In_, &st);
			checkrst(st);
			const auto curve = input.asNurbsCurve();

			checkrst(worldUpCurveFn_.setObject(curve));

			MPointArray cvs;
			checkrst(worldUpCurveFn_.getCVs(cvs, MSpace::kWorld));

			std::vector<Cgr::Point3D> points;

			for (const auto& cv : cvs) {
				points.emplace_back(cv.x, cv.y, cv.z);
			}

			const auto boundary = worldUpSpline_.boundary();

			const auto splineSt = boundary.has_value() ?
				worldUpSpline_.setPoints(points, *boundary) :
				worldUpSpline_.setPoints(points, Cgr::CatmullRomSpline::Boundary::Opened);

			if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
				return MStatus::kFailure;
			}
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pushPointFront(MDataBlock& data)& {
		if (!pushPointFront_State_) {
			return MStatus::kSuccess;
		}

		pushPointFront_State_ = false;
		
		MStatus st;
		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto splineSt = spline_.pushPointFront(Cgr::Point3D{ point[0], point[1], point[2] });

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_pushPointBack(MDataBlock& data)& {
		if (!pushPointBack_State_) {
			return MStatus::kSuccess;
		}
		
		pushPointBack_State_ = false;

		MStatus st;
		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto splineSt = spline_.pushPointBack(Cgr::Point3D{ point[0], point[1], point[2] });

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointBeforePointIndex(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			IndexByParameter = 1,
			IndexByLemgth = 2,
			IndexByLemgthRatio = 3,
			IndexByClosestPoint = 4,
			Index100 = 100
		};

		if (!insertPointBeforePointIndex_State_) {
			return MStatus::kSuccess;
		}

		insertPointBeforePointIndex_State_ = false;

		MStatus st;
		const auto modeInput = data.inputValue(insertPointBeforePointIndex_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::IndexByParameter &&
			mode != InsertMode::IndexByLemgth &&
			mode != InsertMode::IndexByLemgthRatio &&
			mode != InsertMode::IndexByClosestPoint &&
			mode != InsertMode::Index100)
		{
			return MStatus::kInvalidParameter;
		}

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		std::expected<std::size_t, Cgr::CatmullRomSpline::Status> pointIndex{
			std::unexpected{ Cgr::CatmullRomSpline::Status::InvalidArg }
		};

		switch (mode) {
		case InsertMode::IndexByParameter: {
			const auto input = data.inputValue(tParam_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByParameter(input.asDouble());
			break;
		}
		case InsertMode::IndexByLemgth: {
			const auto input = data.inputValue(length_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLength(input.asDouble());
			break;
		}
		case InsertMode::IndexByLemgthRatio: {
			const auto input = data.inputValue(lengthRatio_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLengthRatio(input.asDouble());
			break;
		}
		case InsertMode::IndexByClosestPoint: {
			pointIndex = spline_.pointIndexByClosestPoint(targetPoint);
			break;
		}
		case InsertMode::Index100: {
			pointIndex = 100;
			break;
		}
		default:
			return MStatus::kInvalidParameter;
		}

		if (!pointIndex) {
			return MStatus::kFailure;
		}

		const auto splineSt = spline_.insertPointBeforePointIndex(*pointIndex, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointAfterPointIndex(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			IndexByParameter = 1,
			IndexByLemgth = 2,
			IndexByLemgthRatio = 3,
			IndexByClosestPoint = 4,
			Index100 = 100
		};

		if (!insertPointAfterPointIndex_State_) {
			return MStatus::kSuccess;
		}

		insertPointAfterPointIndex_State_ = false;

		MStatus st;
		const auto modeInput = data.inputValue(insertPointAfterPointIndex_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::IndexByParameter &&
			mode != InsertMode::IndexByLemgth &&
			mode != InsertMode::IndexByLemgthRatio &&
			mode != InsertMode::IndexByClosestPoint &&
			mode != InsertMode::Index100)
		{
			return MStatus::kInvalidParameter;
		}
		
		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		std::expected<std::size_t, Cgr::CatmullRomSpline::Status> pointIndex{
			std::unexpected{ Cgr::CatmullRomSpline::Status::InvalidArg }
		};

		switch (mode) {
		case InsertMode::IndexByParameter: {
			const auto input = data.inputValue(tParam_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByParameter(input.asDouble());
			break;
		}
		case InsertMode::IndexByLemgth: {
			const auto input = data.inputValue(length_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLength(input.asDouble());
			break;
		}
		case InsertMode::IndexByLemgthRatio: {
			const auto input = data.inputValue(lengthRatio_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLengthRatio(input.asDouble());
			break;
		}
		case InsertMode::IndexByClosestPoint: {
			pointIndex = spline_.pointIndexByClosestPoint(targetPoint);
			break;
		}
		case InsertMode::Index100: {
			pointIndex = 100;
			break;
		}
		default:
			return MStatus::kInvalidParameter;
		}

		if (!pointIndex) {
			return MStatus::kFailure;
		}

		const auto splineSt = spline_.insertPointAfterPointIndex(*pointIndex, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointAtParameter(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			ProjectOnCurve = 1,
			ExactTarget = 2
		};
		
		if (!insertPointAtParameter_State_) {
			return MStatus::kSuccess;
		}

		insertPointAtParameter_State_ = false;
		
		MStatus st;
		const auto modeInput = data.inputValue(insertPointAtParameter_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::ProjectOnCurve && mode != InsertMode::ExactTarget) {
			return MStatus::kInvalidParameter;
		}

		const auto tParamInput = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = tParamInput.asDouble();

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		const auto splineSt = (mode == InsertMode::ProjectOnCurve)
			? spline_.insertPointAtParameter(tParam, std::nullopt)
			: spline_.insertPointAtParameter(tParam, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointAtLength(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			ProjectOnCurve = 1,
			ExactTarget = 2
		};

		if (!insertPointAtLength_State_) {
			return MStatus::kSuccess;
		}

		insertPointAtLength_State_ = false;
	
		MStatus st;
		const auto modeInput = data.inputValue(insertPointAtLength_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::ProjectOnCurve && mode != InsertMode::ExactTarget) {
			return MStatus::kInvalidParameter;
		}

		const auto lengthInput = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = lengthInput.asDouble();

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		const auto splineSt = (mode == InsertMode::ProjectOnCurve)
			? spline_.insertPointAtLength(length, std::nullopt)
			: spline_.insertPointAtLength(length, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointAtLengthRatio(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			ProjectOnCurve = 1,
			ExactTarget = 2
		};
		
		if (!insertPointAtLengthRatio_State_) {
			return MStatus::kSuccess;
		}

		insertPointAtLengthRatio_State_ = false;
		
		MStatus st;
		const auto modeInput = data.inputValue(insertPointAtLengthRatio_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::ProjectOnCurve && mode != InsertMode::ExactTarget) {
			return MStatus::kInvalidParameter;
		}

		const auto ratioInput = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = ratioInput.asDouble();

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		const auto splineSt = (mode == InsertMode::ProjectOnCurve)
			? spline_.insertPointAtLengthRatio(ratio, std::nullopt)
			: spline_.insertPointAtLengthRatio(ratio, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_insertPointAtClosestPoint(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			ProjectOnCurve = 1,
			ExactTarget = 2
		};
		
		if (!insertPointAtClosestPoint_State_) {
			return MStatus::kSuccess;
		}

		insertPointAtClosestPoint_State_ = false;

		MStatus st;
		const auto modeInput = data.inputValue(insertPointAtClosestPoint_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::ProjectOnCurve && mode != InsertMode::ExactTarget) {
			return MStatus::kInvalidParameter;
		}

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		const auto splineSt = (mode == InsertMode::ProjectOnCurve)
			? spline_.insertPointAtClosestPoint(targetPoint, std::nullopt)
			: spline_.insertPointAtClosestPoint(targetPoint, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_insertPointAtSegmentIndex(MDataBlock& data)& {
		enum class InsertMode : short {
			None = 0,
			ProjectOnCurve = 1,
			ExactTarget = 2
		};
		
		if (!insertPointAtSegmentIndex_State_) {
			return MStatus::kSuccess;
		}

		insertPointAtSegmentIndex_State_ = false;
		
		MStatus st;
		const auto modeInput = data.inputValue(insertPointAtSegmentIndex_In_, &st);
		checkrst(st);

		const auto mode = static_cast<InsertMode>(modeInput.asShort());
		if (mode == InsertMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != InsertMode::ProjectOnCurve && mode != InsertMode::ExactTarget) {
			return MStatus::kInvalidParameter;
		}

		const auto segmentInput = data.outputValue(segmentIndexByParameter_Out_, &st);
		checkrst(st);
		const auto segmentIndex = static_cast<std::size_t>(segmentInput.asInt64());

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		const auto splineSt = (mode == InsertMode::ProjectOnCurve)
			? spline_.insertPointAtSegmentIndex(segmentIndex, std::nullopt)
			: spline_.insertPointAtSegmentIndex(segmentIndex, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_replacePoint(MDataBlock& data)& {
		enum class ReplaceMode : short {
			None = 0,
			IndexByParameter = 1,
			IndexByLemgth = 2,
			IndexByLemgthRatio = 3,
			IndexByClosestPoint = 4
		};

		if (!replacePoint_State_) {
			return MStatus::kSuccess;
		}

		replacePoint_State_ = false;

		MStatus st;
		const auto modeInput = data.inputValue(replacePoint_In_, &st);
		checkrst(st);

		const auto mode = static_cast<ReplaceMode>(modeInput.asShort());
		if (mode == ReplaceMode::None) {
			return MStatus::kSuccess;
		}

		if (mode != ReplaceMode::IndexByParameter &&
			mode != ReplaceMode::IndexByLemgth &&
			mode != ReplaceMode::IndexByLemgthRatio &&
			mode != ReplaceMode::IndexByClosestPoint)
		{
			return MStatus::kInvalidParameter;
		}
		
		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& rawPoint = targetInput.asDouble3();

		const Cgr::Point3D targetPoint{ rawPoint[0], rawPoint[1], rawPoint[2] };

		std::expected<std::size_t, Cgr::CatmullRomSpline::Status> pointIndex{
			std::unexpected{ Cgr::CatmullRomSpline::Status::InvalidArg }
		};

		switch (mode) {
		case ReplaceMode::IndexByParameter: {
			const auto input = data.inputValue(tParam_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByParameter(input.asDouble());
			break;
		}
		case ReplaceMode::IndexByLemgth: {
			const auto input = data.inputValue(length_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLength(input.asDouble());
			break;
		}
		case ReplaceMode::IndexByLemgthRatio: {
			const auto input = data.inputValue(lengthRatio_In_, &st);
			checkrst(st);
			pointIndex = spline_.pointIndexByLengthRatio(input.asDouble());
			break;
		}
		case ReplaceMode::IndexByClosestPoint: {
			pointIndex = spline_.pointIndexByClosestPoint(targetPoint);
			break;
		}
		default:
			return MStatus::kInvalidParameter;
		}

		if (!pointIndex) {
			return MStatus::kFailure;
		}
		
		const auto splineSt = spline_.replacePoint(*pointIndex, targetPoint);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_removePoint(MDataBlock& data)& {
		if (!removePoint_State_) {
			return MStatus::kSuccess;
		}

		removePoint_State_ = false;
		
		MStatus st;
		const auto input = data.inputValue(removePoint_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(input.asShort());

		const auto splineSt = spline_.removePoint(pointIndex);

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_reverse(MDataBlock& data)& {
		if (!reverse_State_) {
			return MStatus::kSuccess;
		}

		reverse_State_ = false;

		const auto splineSt = spline_.reverse();

		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_boundary(MDataBlock& data)& {
		MStatus st;

		const auto boundary = spline_.boundary();
		if (!boundary) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(boundary_TextOut_, &st);
		checkrst(st);

		switch (*boundary) {
		case Cgr::CatmullRomSpline::Boundary::Opened:
			output.set(MString{ "boundary: Opened" });
			break;
		case Cgr::CatmullRomSpline::Boundary::Closed:
			output.set(MString{ "boundary: Closed" });
			break;
		default:
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_setBoundary(MDataBlock& data)& {
		if (!setBoundary_State_) {
			return MStatus::kSuccess;
		}

		setBoundary_State_ = false;
		
		MStatus st;
		const auto input = data.inputValue(setBoundary_In_, &st);
		checkrst(st);

		const auto mode = static_cast<Cgr::CatmullRomSpline::Boundary>(input.asShort());
		if (mode != Cgr::CatmullRomSpline::Boundary::Opened &&
			mode != Cgr::CatmullRomSpline::Boundary::Closed)
		{
			return MStatus::kInvalidParameter;
		}

		auto splineSt = spline_.setBoundary(mode);
		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		splineSt = worldUpSpline_.setBoundary(mode);
		if (splineSt != Cgr::CatmullRomSpline::Status::Success) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointsCount_Out_(MDataBlock& data)& {
		MStatus st;

		const auto count = spline_.pointsCount();
		if (!count) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointsCount_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*count));

		MString text{ "pointsCount: " };
		text += static_cast<unsigned int>(*count);

		output = data.outputValue(pointsCount_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_points(MDataBlock& data)& {
		MStatus st;

		{
			const auto splinePoints = spline_.points();
			if (!splinePoints) {
				return MStatus::kFailure;
			}

			MPointArray mayaPoints;

			for (const auto& point : *splinePoints) {
				checkrst(mayaPoints.append(point.x, point.y, point.z));
			}

			MFnPointArrayData arrayFn;
			const auto dataObject = arrayFn.create(mayaPoints, &st);
			checkrst(st);

			auto output = data.outputValue(splineOriginPointsBlock, &st);
			checkrst(st);
			checkrst(output.set(dataObject));
		}

		{
			const auto splinePoints = worldUpSpline_.points();
			if (!splinePoints) {
				return MStatus::kFailure;
			}

			MPointArray mayaPoints;

			for (const auto& point : *splinePoints) {
				checkrst(mayaPoints.append(point.x, point.y, point.z));
			}

			MFnPointArrayData arrayFn;
			const auto dataObject = arrayFn.create(mayaPoints, &st);
			checkrst(st);

			auto output = data.outputValue(worldUpSplineOriginPointsBlock, &st);
			checkrst(st);
			checkrst(output.set(dataObject));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointsView(MDataBlock& data)& {
		const auto view = spline_.pointsView();
		if (!view) {
			return MStatus::kFailure;
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_boundingBoxes(MDataBlock& data)& {
		const auto boxes = spline_.boundingBoxes();
		if (!boxes) {
			return MStatus::kFailure;
		}

		MPointArray points;

		for (const auto& box : *boxes) {
			const auto lineList = box.lineList();
			if (!lineList) {
				return MStatus::kFailure;
			}

			for (const auto& point : *lineList) {
				checkrst(points.append(point.x, point.y, point.z));
			}
		}

		MStatus st;

		MFnPointArrayData arrayFn;
		const auto dataObject = arrayFn.create(points, &st);
		checkrst(st);

		auto output = data.outputValue(boundingBoxesPointsBlock, &st);
		checkrst(st);
		checkrst(output.set(dataObject));

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_totalBoundingBox_Out_(MDataBlock& data)& {
		MStatus st;

		const auto box = spline_.totalBoundingBox();
		if (!box) {
			return MStatus::kFailure;
		}

		const auto corners = box->corners();
		if (!corners) {
			return MStatus::kFailure;
		}

		MIntArray faceCounts;
		MIntArray faceConnects;

		// Backface
		faceCounts.append(4);
		faceConnects.append(4);
		faceConnects.append(5);
		faceConnects.append(6);
		faceConnects.append(7);

		// Frontface
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(1);
		faceConnects.append(2);
		faceConnects.append(3);

		// LeftFace
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(1);
		faceConnects.append(5);
		faceConnects.append(6);

		// RightFace
		faceCounts.append(4);
		faceConnects.append(2);
		faceConnects.append(4);
		faceConnects.append(7);
		faceConnects.append(3);

		// TopFace
		faceCounts.append(4);
		faceConnects.append(1);
		faceConnects.append(5);
		faceConnects.append(4);
		faceConnects.append(2);

		// BottomFace
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(3);
		faceConnects.append(7);
		faceConnects.append(6);

		MFloatPointArray vertices{ 8 };
		unsigned int i{};

		for (const auto& corner : *corners) {
			vertices[i].x = static_cast<float>(corner.x);
			vertices[i].y = static_cast<float>(corner.y);
			vertices[i].z = static_cast<float>(corner.z);
			++i;
		}

		MFnMesh meshFn;
		MFnMeshData meshDataFn;

		const auto meshData = meshDataFn.create(&st);
		checkrst(st);

		meshFn.create(
			vertices.length(), 
			faceCounts.length(), 
			vertices,
			faceCounts,
			faceConnects, 
			meshData, 
			&st);

		checkrst(st);

		auto output = data.outputValue(totalBoundingBox_Out_, &st);
		checkrst(st);
		checkrst(output.set(meshData));

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentBoundingBox_Out_(MDataBlock& data)& {
		MStatus st;

		const auto segmentInput = data.inputValue(segmentBoundingBox_In_, &st);
		checkrst(st);
		const auto segmentIndex = static_cast<std::size_t>(segmentInput.asShort());
		
		const auto box = spline_.segmentBoundingBox(segmentIndex);
		if (!box) {
			return MStatus::kFailure;
		}

		const auto corners = box->corners();
		if (!corners) {
			return MStatus::kFailure;
		}
		
		MIntArray faceCounts;
		MIntArray faceConnects;

		// Backface
		faceCounts.append(4);
		faceConnects.append(4);
		faceConnects.append(5);
		faceConnects.append(6);
		faceConnects.append(7);

		// Frontface
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(1);
		faceConnects.append(2);
		faceConnects.append(3);

		// LeftFace
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(1);
		faceConnects.append(5);
		faceConnects.append(6);

		// RightFace
		faceCounts.append(4);
		faceConnects.append(2);
		faceConnects.append(4);
		faceConnects.append(7);
		faceConnects.append(3);

		// TopFace
		faceCounts.append(4);
		faceConnects.append(1);
		faceConnects.append(5);
		faceConnects.append(4);
		faceConnects.append(2);

		// BottomFace
		faceCounts.append(4);
		faceConnects.append(0);
		faceConnects.append(3);
		faceConnects.append(7);
		faceConnects.append(6);

		MFloatPointArray vertices{ 8 };
		unsigned int i{};

		for (const auto& corner : *corners) {
			vertices[i].x = static_cast<float>(corner.x);
			vertices[i].y = static_cast<float>(corner.y);
			vertices[i].z = static_cast<float>(corner.z);
			++i;
		}

		MFnMesh meshFn;
		MFnMeshData meshDataFn;

		const auto meshData = meshDataFn.create(&st);
		checkrst(st);

		meshFn.create(
			vertices.length(), 
			faceCounts.length(),
			vertices, 
			faceCounts,
			faceConnects,
			meshData,
			&st);

		checkrst(st);

		auto output = data.outputValue(segmentBoundingBox_Out_, &st);
		checkrst(st);
		checkrst(output.set(meshData));

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointIndexByParameter_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = input.asDouble();

		const auto pointIndex = spline_.pointIndexByParameter(tParam);
		if (!pointIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointIndexByParameter_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*pointIndex));

		MString text{ "pointIndexByParameter: " };
		text += static_cast<unsigned int>(*pointIndex);

		output = data.outputValue(pointIndexByParameter_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointIndexByLength_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = input.asDouble();

		const auto pointIndex = spline_.pointIndexByLength(length);
		if (!pointIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointIndexByLength_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*pointIndex));

		MString text{ "pointIndexByLength: " };
		text += static_cast<unsigned int>(*pointIndex);

		output = data.outputValue(pointIndexByLength_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointIndexByLengthRatio_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = input.asDouble();

		const auto pointIndex = spline_.pointIndexByLengthRatio(ratio);
		if (!pointIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointIndexByLengthRatio_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*pointIndex));

		MString text{ "pointIndexByLengthRatio: " };
		text += static_cast<unsigned int>(*pointIndex);

		output = data.outputValue(pointIndexByLengthRatio_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointIndexByClosestPoint_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto pointIndex = spline_.pointIndexByClosestPoint(
			Cgr::Point3D{ point[0], point[1], point[2] });

		if (!pointIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointIndexByClosestPoint_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*pointIndex));

		MString text{ "pointIndexByClosestPoint: " };
		text += static_cast<unsigned int>(*pointIndex);

		output = data.outputValue(pointIndexByClosestPoint_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_adaptiveSample(MDataBlock& data)& {
		MStatus st;

		const auto toleranceInput = data.inputValue(adaptiveSampleTolerance_In_, &st);
		checkrst(st);
		const auto tolerance = toleranceInput.asDouble();

		const auto cameraPosInput = data.inputValue(adaptiveSampleUseCameraPos_In_, &st);
		checkrst(st);
		const auto useCameraPos = cameraPosInput.asBool();

		std::optional<Cgr::CameraLodSettings> lodSettings;

		if (useCameraPos) {
			Cgr::CameraLodSettings lod;

			const auto refDistanceInput = data.inputValue(adaptiveSampleReferenceDistance_In_, &st);
			checkrst(st);
			lod.referenceDistance = refDistanceInput.asDouble();

			const auto factorMinInput = data.inputValue(adaptiveSampleMinDistance_In_, &st);
			checkrst(st);
			lod.minDistance = factorMinInput.asDouble();

			const auto factorMaxInput = data.inputValue(adaptiveSampleMaxDistance_In_, &st);
			checkrst(st);
			lod.maxDistance = factorMaxInput.asDouble();
			
			const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
			checkrst(st);
			const auto& point = targetInput.asDouble3();

			lod.cameraPos = Cgr::Point3D{ point[0], point[1], point[2] };

			lodSettings = lod;
		}

		{
			const auto paramPoints = spline_.adaptiveSample(tolerance, lodSettings);
			if (!paramPoints) {
				return MStatus::kFailure;
			}

			MPointArray mayaPoints;

			for (const auto& paramPoint : paramPoints.value()) {
				checkrst(mayaPoints.append(
					paramPoint.point.x,
					paramPoint.point.y,
					paramPoint.point.z)
				);
			}

			MFnPointArrayData arrayFn;
			const auto dataObject = arrayFn.create(mayaPoints, &st);
			checkrst(st);

			auto output = data.outputValue(splineAdaptivePointsBlock, &st);
			checkrst(st);
			checkrst(output.set(dataObject));
		}

		{
			const auto paramPoints = worldUpSpline_.adaptiveSample(tolerance, lodSettings);
			if (!paramPoints) {
				return MStatus::kFailure;
			}

			MPointArray mayaPoints;

			for (const auto& paramPoint : paramPoints.value()) {
				checkrst(mayaPoints.append(
					paramPoint.point.x,
					paramPoint.point.y,
					paramPoint.point.z)
				);
			}

			MFnPointArrayData arrayFn;
			const auto dataObject = arrayFn.create(mayaPoints, &st);
			checkrst(st);

			auto output = data.outputValue(worldUpSplineAdaptivePointsBlock, &st);
			checkrst(st);
			checkrst(output.set(dataObject));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointByPointIndex_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(input.asShort());

		const auto point = spline_.pointByPointIndex(pointIndex);
		if (!point) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointByPointIndex_TOut_, &st);
		checkrst(st);
		output.set(point->x, point->y, point->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointByParameter_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = input.asDouble();

		const auto point = spline_.pointByParameter(tParam);
		if (!point) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointByParameter_TOut_, &st);
		checkrst(st);
		output.set(point->x, point->y, point->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointByLength_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = input.asDouble();

		const auto point = spline_.pointByLength(length);
		if (!point) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointByLength_TOut_, &st);
		checkrst(st);
		output.set(point->x, point->y, point->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_pointByLengthRatio_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = input.asDouble();

		const auto point = spline_.pointByLengthRatio(ratio);
		if (!point) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(pointByLengthRatio_TOut_, &st);
		checkrst(st);
		output.set(point->x, point->y, point->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_closestPoint_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto closest = spline_.closestPoint(Cgr::Point3D{ point[0], point[1], point[2] });
		if (!closest) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(closestPoint_TOut_, &st);
		checkrst(st);
		output.set(
			closest->point.x,
			closest->point.y,
			closest->point.z
		);

		closestPointParam_ = closest->tParam;

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentsCount_Out_(MDataBlock& data)& {
		MStatus st;

		const auto count = spline_.segmentsCount();
		if (!count) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(segmentsCount_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*count));

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentIndexByParameter_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = input.asDouble();

		const auto segmentIndex = spline_.segmentIndexByParameter(tParam);
		if (!segmentIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(segmentIndexByParameter_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*segmentIndex));

		MString text{ "segmentIndexByParameter: " };
		text += static_cast<unsigned int>(*segmentIndex);

		output = data.outputValue(segmentIndexByParameter_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentIndexByLength_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = input.asDouble();

		const auto segmentIndex = spline_.segmentIndexByLength(length);
		if (!segmentIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(segmentIndexByLength_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*segmentIndex));

		MString text{ "segmentIndexByLength: " };
		text += static_cast<unsigned int>(*segmentIndex);

		output = data.outputValue(segmentIndexByLength_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentIndexByLengthRatio_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = input.asDouble();

		const auto segmentIndex = spline_.segmentIndexByLengthRatio(ratio);
		if (!segmentIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(segmentIndexByLengthRatio_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*segmentIndex));

		MString text{ "segmentIndexByLengthRatio: " };
		text += static_cast<unsigned int>(*segmentIndex);

		output = data.outputValue(segmentIndexByLengthRatio_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_segmentIndexByClosestPoint_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto segmentIndex = 
			spline_.segmentIndexByClosestPoint(Cgr::Point3D{ point[0], point[1], point[2] });

		if (!segmentIndex) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(segmentIndexByClosestPoint_Out_, &st);
		checkrst(st);
		output.set(static_cast<MInt64>(*segmentIndex));

		MString text{ "segmentIndexByClosestPoint: " };
		text += static_cast<unsigned int>(*segmentIndex);

		output = data.outputValue(segmentIndexByClosestPoint_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_parameterByPointIndex_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(input.asShort());

		const auto tParam = spline_.parameterByPointIndex(pointIndex);
		if (!tParam) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(parameterByPointIndex_Out_, &st);
		checkrst(st);
		output.set(*tParam);

		MString text{ "parameterByPointIndex: " };
		text += *tParam;

		output = data.outputValue(parameterByPointIndex_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_parameterByLength_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = input.asDouble();

		const auto tParam = spline_.parameterByLength(length);
		if (!tParam) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(parameterByLength_Out_, &st);
		checkrst(st);
		output.set(*tParam);

		MString text{ "parameterByLength: " };
		text += *tParam;

		output = data.outputValue(parameterByLength_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_parameterByLengthRatio_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = input.asDouble();

		const auto tParam = spline_.parameterByLengthRatio(ratio);
		if (!tParam) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(parameterByLengthRatio_Out_, &st);
		checkrst(st);
		output.set(*tParam);

		MString text{ "parameterByLengthRatio: " };
		text += *tParam;

		output = data.outputValue(parameterByLengthRatio_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_parameterByClosestPoint_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto tParam = 
			spline_.parameterByClosestPoint(Cgr::Point3D{ point[0], point[1], point[2] });

		if (!tParam) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(parameterByClosestPoint_Out_, &st);
		checkrst(st);
		output.set(*tParam);

		MString text{ "parameterByClosestPoint: " };
		text += *tParam;

		output = data.outputValue(parameterByClosestPoint_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_length_Out_(MDataBlock& data)& {
		MStatus st;

		const auto length = spline_.length();
		if (!length) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(length_Out_, &st);
		checkrst(st);
		output.set(*length);

		MString text{ "length: " };
		text += *length;

		output = data.outputValue(length_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRom::update_lengthByPointIndex_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(input.asShort());

		const auto length = spline_.lengthByPointIndex(pointIndex);
		if (!length) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(lengthByPointIndex_Out_, &st);
		checkrst(st);
		output.set(*length);

		MString text{ "lengthByPointIndex: " };
		text += *length;

		output = data.outputValue(lengthByPointIndex_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_lengthByParameter_Out_(MDataBlock& data)& {
		MStatus st;
		
		const auto input = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = input.asDouble();

		const auto length = spline_.lengthByParameter(tParam);
		if (!length) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(lengthByParameter_Out_, &st);
		checkrst(st);
		output.set(*length);

		MString text{ "lengthByParameter: " };
		text += *length;

		output = data.outputValue(lengthByParameter_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_lengthByLengthRatio_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = input.asDouble();

		const auto length = spline_.lengthByLengthRatio(ratio);
		if (!length) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(lengthByLengthRatio_Out_, &st);
		checkrst(st);
		output.set(*length);

		MString text{ "lengthByLengthRatio: " };
		text += *length;

		output = data.outputValue(lengthByLengthRatio_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_lengthRatioByLength_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = input.asDouble();

		const auto ratio = spline_.lengthRatioByLength(length);
		if (!ratio) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(lengthRatioByLength_Out_, &st);
		checkrst(st);
		output.set(*ratio);

		MString text{ "lengthRatioByLength: " };
		text += *ratio;

		output = data.outputValue(lengthRatioByLength_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_lengthByClosestPoint_Out_(MDataBlock& data)& {
		MStatus st;

		const auto input = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = input.asDouble3();

		const auto length = 
			spline_.lengthByClosestPoint(Cgr::Point3D{ point[0], point[1], point[2] });

		if (!length) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(lengthByClosestPoint_Out_, &st);
		checkrst(st);
		output.set(*length);

		MString text{ "lengthByClosestPoint: " };
		text += *length;

		output = data.outputValue(lengthByClosestPoint_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_tangentByPointIndex_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto indexInput = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(indexInput.asShort());

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto tangent = spline_.tangentByPointIndex(pointIndex, normalized);
		if (!tangent) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(tangentByPointIndex_TOut_, &st);
		checkrst(st);
		output.set(tangent->x, tangent->y, tangent->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_tangentByParameter_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto paramInput = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = paramInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto tangent = spline_.tangentByParameter(tParam, normalized);
		if (!tangent) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(tangentByParameter_TOut_, &st);
		checkrst(st);
		output.set(tangent->x, tangent->y, tangent->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_tangentByLength_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto lengthInput = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = lengthInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto tangent = spline_.tangentByLength(length, normalized);
		if (!tangent) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(tangentByLength_TOut_, &st);
		checkrst(st);
		output.set(tangent->x, tangent->y, tangent->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_tangentByLengthRatio_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto ratioInput = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = ratioInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto tangent = spline_.tangentByLengthRatio(ratio, normalized);
		if (!tangent) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(tangentByLengthRatio_TOut_, &st);
		checkrst(st);
		output.set(tangent->x, tangent->y, tangent->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_tangentByClosestPoint_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = targetInput.asDouble3();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto tangent = spline_.tangentByClosestPoint(
			Cgr::Point3D{ point[0], point[1], point[2] }, normalized);

		if (!tangent) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(tangentByClosestPoint_TOut_, &st);
		checkrst(st);
		output.set(tangent->x, tangent->y, tangent->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_normalByPointIndex_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto indexInput = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(indexInput.asShort());

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto normal = spline_.normalByPointIndex(pointIndex, normalized);
		if (!normal) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(normalByPointIndex_TOut_, &st);
		checkrst(st);
		output.set(normal->x, normal->y, normal->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_normalByParameter_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto paramInput = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = paramInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto normal = spline_.normalByParameter(tParam, normalized);
		if (!normal) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(normalByParameter_TOut_, &st);
		checkrst(st);
		output.set(normal->x, normal->y, normal->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_normalByLength_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto lengthInput = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = lengthInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto normal = spline_.normalByLength(length, normalized);
		if (!normal) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(normalByLength_TOut_, &st);
		checkrst(st);
		output.set(normal->x, normal->y, normal->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_normalByLengthRatio_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto ratioInput = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = ratioInput.asDouble();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto normal = spline_.normalByLengthRatio(ratio, normalized);
		if (!normal) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(normalByLengthRatio_TOut_, &st);
		checkrst(st);
		output.set(normal->x, normal->y, normal->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_normalByClosestPoint_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = targetInput.asDouble3();

		const auto normalizedInput = data.inputValue(tangenNormalNormalized_In_, &st);
		checkrst(st);
		const auto normalized = normalizedInput.asBool();

		const auto normal = spline_.normalByClosestPoint(
			Cgr::Point3D{ point[0], point[1], point[2] }, normalized);

		if (!normal) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(normalByClosestPoint_TOut_, &st);
		checkrst(st);
		output.set(normal->x, normal->y, normal->z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_curvatureByPointIndex_Out_(MDataBlock& data)& {
		MStatus st;

		const auto indexInput = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto pointIndex = static_cast<std::size_t>(indexInput.asShort());

		const auto curvature = spline_.curvatureByPointIndex(pointIndex);
		if (!curvature) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(curvatureByPointIndex_Out_, &st);
		checkrst(st);
		output.set(*curvature);

		MString text{ "curvatureByPointIndex: " };
		text += *curvature;

		output = data.outputValue(curvatureByPointIndex_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_curvatureByParameter_Out_(MDataBlock& data)& {
		MStatus st;

		const auto paramInput = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = paramInput.asDouble();

		const auto curvature = spline_.curvatureByParameter(tParam);
		if (!curvature) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(curvatureByParameter_Out_, &st);
		checkrst(st);
		output.set(*curvature);

		MString text{ "curvatureByParameter: " };
		text += *curvature;

		output = data.outputValue(curvatureByParameter_TextOut_, &st);
		checkrst(st);
		output.set(text);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_curvatureByLength_Out_(MDataBlock& data)& {
		MStatus st;

		const auto lengthInput = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = lengthInput.asDouble();

		const auto curvature = spline_.curvatureByLength(length);
		if (!curvature) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(curvatureByLength_Out_, &st);
		checkrst(st);
		output.set(*curvature);

		MString text{ "curvatureByLength: " };
		text += *curvature;

		output = data.outputValue(curvatureByLength_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_curvatureByLengthRatio_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto ratioInput = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = ratioInput.asDouble();

		const auto curvature = spline_.curvatureByLengthRatio(ratio);
		if (!curvature) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(curvatureByLengthRatio_Out_, &st);
		checkrst(st);
		output.set(*curvature);

		MString text{ "curvatureByLengthRatio: " };
		text += *curvature;

		output = data.outputValue(curvatureByLengthRatio_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_curvatureByClosestPoint_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = targetInput.asDouble3();

		const auto curvature = 
			spline_.curvatureByClosestPoint(Cgr::Point3D{ point[0], point[1], point[2] });

		if (!curvature) {
			return MStatus::kFailure;
		}

		auto output = data.outputValue(curvatureByClosestPoint_Out_, &st);
		checkrst(st);
		output.set(*curvature);

		MString text{ "curvatureByClosestPoint: " };
		text += *curvature;

		output = data.outputValue(curvatureByClosestPoint_TextOut_, &st);
		checkrst(st);
		output.set(text);
		
		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_basisByPointIndex_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto indexInput = data.inputValue(pointIndex_In_, &st);
		checkrst(st);
		const auto index = static_cast<std::size_t>(indexInput.asShort());

		const auto basis = spline_.basisByPointIndex(index);
		if (!basis) {
			return MStatus::kFailure;
		}

		const auto& tangent = basis->tangent;

		auto output = data.outputValue(basisByPointIndex_TanTOut_, &st);
		checkrst(st);
		output.set(tangent.x, tangent.y, tangent.z);

		const auto& binormal = basis->binormal;

		output = data.outputValue(basisByPointIndex_BinTOut_, &st);
		checkrst(st);
		output.set(binormal.x, binormal.y, binormal.z);

		const auto& normal = basis->normal;

		output = data.outputValue(basisByPointIndex_NorTOut_, &st);
		checkrst(st);
		output.set(normal.x, normal.y, normal.z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_basisByParameter_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto paramInput = data.inputValue(tParam_In_, &st);
		checkrst(st);
		const auto tParam = paramInput.asDouble();

		const auto basis = spline_.basisByParameter(tParam);
		if (!basis) {
			return MStatus::kFailure;
		}

		const auto& tangent = basis->tangent;

		auto output = data.outputValue(basisByParameter_TanTOut_, &st);
		checkrst(st);
		output.set(tangent.x, tangent.y, tangent.z);

		const auto& binormal = basis->binormal;

		output = data.outputValue(basisByParameter_BinTOut_, &st);
		checkrst(st);
		output.set(binormal.x, binormal.y, binormal.z);

		const auto& normal = basis->normal;

		output = data.outputValue(basisByParameter_NorTOut_, &st);
		checkrst(st);
		output.set(normal.x, normal.y, normal.z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_basisByLength_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto lengthInput = data.inputValue(length_In_, &st);
		checkrst(st);
		const auto length = lengthInput.asDouble();

		const auto basis = spline_.basisByLength(length);
		if (!basis) {
			return MStatus::kFailure;
		}

		const auto& tangent = basis->tangent;

		auto output = data.outputValue(basisByLength_TanTOut_, &st);
		checkrst(st);
		output.set(tangent.x, tangent.y, tangent.z);

		const auto& binormal = basis->binormal;

		output = data.outputValue(basisByLength_BinTOut_, &st);
		checkrst(st);
		output.set(binormal.x, binormal.y, binormal.z);

		const auto& normal = basis->normal;

		output = data.outputValue(basisByLength_NorTOut_, &st);
		checkrst(st);
		output.set(normal.x, normal.y, normal.z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_basisByLengthRatio_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto ratioInput = data.inputValue(lengthRatio_In_, &st);
		checkrst(st);
		const auto ratio = ratioInput.asDouble();

		const auto basis = spline_.basisByLengthRatio(ratio);
		if (!basis) {
			return MStatus::kFailure;
		}

		const auto& tangent = basis->tangent;

		auto output = data.outputValue(basisByLengthRatio_TanTOut_, &st);
		checkrst(st);
		output.set(tangent.x, tangent.y, tangent.z);

		const auto& binormal = basis->binormal;

		output = data.outputValue(basisByLengthRatio_BinTOut_, &st);
		checkrst(st);
		output.set(binormal.x, binormal.y, binormal.z);

		const auto& normal = basis->normal;

		output = data.outputValue(basisByLengthRatio_NorTOut_, &st);
		checkrst(st);
		output.set(normal.x, normal.y, normal.z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_basisByClosestPoint_TOut_(MDataBlock& data)& {
		MStatus st;

		const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
		checkrst(st);
		const auto& point = targetInput.asDouble3();

		const auto basis = 
			spline_.basisByClosestPoint(Cgr::Point3D{ point[0], point[1], point[2] });

		if (!basis) {
			return MStatus::kFailure;
		}

		const auto& tangent = basis->tangent;

		auto output = data.outputValue(basisByClosestPoint_TanTOut_, &st);
		checkrst(st);
		output.set(tangent.x, tangent.y, tangent.z);

		const auto& binormal = basis->binormal;

		output = data.outputValue(basisByClosestPoint_BinTOut_, &st);
		checkrst(st);
		output.set(binormal.x, binormal.y, binormal.z);

		const auto& normal = basis->normal;

		output = data.outputValue(basisByClosestPoint_NorTOut_, &st);
		checkrst(st);
		output.set(normal.x, normal.y, normal.z);

		return MStatus::kSuccess;
	}

	MStatus CatmullRom::update_adaptiveBasises(MDataBlock& data)& {
		enum class FrameOrientation {
			ParallelTransport,
			WorldUp
		};
		
		MStatus st;

		const auto toleranceInput = data.inputValue(adaptiveSampleTolerance_In_, &st);
		checkrst(st);
		const auto tolerance = toleranceInput.asDouble();

		const auto cameraPosInput = data.inputValue(adaptiveSampleUseCameraPos_In_, &st);
		checkrst(st);
		const auto useCameraPos = cameraPosInput.asBool();

		std::optional<Cgr::CameraLodSettings> lodSettings;

		if (useCameraPos) {
			Cgr::CameraLodSettings lod;

			const auto refDistanceInput = data.inputValue(adaptiveSampleReferenceDistance_In_, &st);
			checkrst(st);
			lod.referenceDistance = refDistanceInput.asDouble();

			const auto factorMinInput = data.inputValue(adaptiveSampleMinDistance_In_, &st);
			checkrst(st);
			lod.minDistance = factorMinInput.asDouble();

			const auto factorMaxInput = data.inputValue(adaptiveSampleMaxDistance_In_, &st);
			checkrst(st);
			lod.maxDistance = factorMaxInput.asDouble();

			const auto targetInput = data.inputValue(targetPoint_TIn_, &st);
			checkrst(st);
			const auto& point = targetInput.asDouble3();

			lod.cameraPos = Cgr::Point3D{ point[0], point[1], point[2] };

			lodSettings = lod;
		}

		const auto frameOrientationInput = data.inputValue(adaptiveeBasisesFrameOrientation_In_, &st);
		checkrst(st);
		const auto frameOrientation = static_cast<FrameOrientation>(frameOrientationInput.asShort());

		if (frameOrientation != FrameOrientation::ParallelTransport &&
			frameOrientation != FrameOrientation::WorldUp)
		{
			return MStatus::kInvalidParameter;
		}

		const auto worldUpOrientationInput = data.inputValue(adaptiveeBasisesWorldUpOrientation_In_, &st);
		checkrst(st);
		const auto worldUpOrientation = static_cast<Cgr::BasisesWorldUpOrientation>(worldUpOrientationInput.asShort());

		if (worldUpOrientation != Cgr::BasisesWorldUpOrientation::tParam &&
			worldUpOrientation != Cgr::BasisesWorldUpOrientation::ClosestPoint)
		{
			return MStatus::kInvalidParameter;
		}
		
		const auto useWorldUpSplineInput = data.inputValue(adaptiveeBasisesUseWorldUpSpline_In_, &st);
		checkrst(st);
		const auto useWorldUpSpline = useWorldUpSplineInput.asBool();

		if (worldUpOrientation != Cgr::BasisesWorldUpOrientation::tParam &&
			worldUpOrientation != Cgr::BasisesWorldUpOrientation::ClosestPoint)
		{
			return MStatus::kInvalidParameter;
		}
		
		const auto basises = frameOrientation == FrameOrientation::ParallelTransport
			? spline_.adaptiveBasisesByParallelTransport(tolerance, lodSettings)
			: useWorldUpSpline 
				? spline_.adaptiveBasisesByWorldUp(tolerance, lodSettings, worldUpOrientation, worldUpSpline_)
				: spline_.adaptiveBasisesByWorldUp(tolerance, lodSettings, worldUpOrientation, std::nullopt);
			
		if (!basises) {
			return MStatus::kFailure;
		}

		MPointArray tangents;
		MPointArray binormals;
		MPointArray normals;

		for (const auto& basis : basises.value()) {
			checkrst(tangents.append(
				basis.point.x,
				basis.point.y,
				basis.point.z)
			);

			checkrst(tangents.append(
				basis.point.x + basis.tangent.x,
				basis.point.y + basis.tangent.y,
				basis.point.z + basis.tangent.z)
			);

			checkrst(binormals.append(
				basis.point.x,
				basis.point.y,
				basis.point.z)
			);

			checkrst(binormals.append(
				basis.point.x + basis.binormal.x,
				basis.point.y + basis.binormal.y,
				basis.point.z + basis.binormal.z)
			);

			checkrst(normals.append(
				basis.point.x,
				basis.point.y,
				basis.point.z)
			);

			checkrst(normals.append(
				basis.point.x + basis.normal.x,
				basis.point.y + basis.normal.y,
				basis.point.z + basis.normal.z)
			);
		}

		MFnPointArrayData arrayFn;
		const auto tangentsData = arrayFn.create(tangents, &st);
		checkrst(st);

		auto output = data.outputValue(adaptiveeBasisesTanBlock, &st);
		checkrst(st);
		checkrst(output.set(tangentsData));

		const auto binormalsData = arrayFn.create(binormals, &st);
		checkrst(st);

		output = data.outputValue(adaptiveeBasisesBinBlock, &st);
		checkrst(st);
		checkrst(output.set(binormalsData));

		const auto normalsData = arrayFn.create(normals, &st);
		checkrst(st);

		output = data.outputValue(adaptiveeBasisesNorBlock, &st);
		checkrst(st);
		checkrst(output.set(normalsData));

		return MStatus::kSuccess;
	}
}

namespace Cgrt
{
	MStatus CatmullRomDraw::Data::obtainAdaptiveSamplePoints(MObject drawNode)& {
		MStatus st;
		
		MPlug plug{ drawNode, CatmullRom::splineAdaptivePointsBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);
		
		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto points = arrayFn.array(&st);
		checkrst(st);

		checkrst(adaptiveSamplePoints.clear());

		for (const auto& point : points) {
			checkrst(adaptiveSamplePoints.append(point));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainSplineOriginPoints(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::splineOriginPointsBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto points = arrayFn.array(&st);
		checkrst(st);

		checkrst(originPoints.clear());

		for (const auto& point : points) {
			checkrst(originPoints.append(point));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainBoundingBoxesPoints(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::boundingBoxesPointsBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto points = arrayFn.array(&st);
		checkrst(st);

		checkrst(boundingBoxesPoints.clear());

		for (const auto& point : points) {
			checkrst(boundingBoxesPoints.append(point));
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRomDraw::Data::obtainWorldUpAdaptiveSamplePoints(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::worldUpSplineAdaptivePointsBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto points = arrayFn.array(&st);
		checkrst(st);

		checkrst(worldUpAdaptiveSamplePoints.clear());

		for (const auto& point : points) {
			checkrst(worldUpAdaptiveSamplePoints.append(point));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainWorldUpSplineOriginPoints(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::worldUpSplineOriginPointsBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto points = arrayFn.array(&st);
		checkrst(st);

		checkrst(worldUpOriginPoints.clear());

		for (const auto& point : points) {
			checkrst(worldUpOriginPoints.append(point));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainAdaptiveBasisesTangents(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveeBasisesTanBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto tangents = arrayFn.array(&st);
		checkrst(st);

		checkrst(adaptiveBasisesTangents.clear());

		for (const auto& tangent : tangents) {
			checkrst(adaptiveBasisesTangents.append(tangent));
		}

		return MStatus::kSuccess;
	}
	
	MStatus CatmullRomDraw::Data::obtainAdaptiveBasisesBinormals(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveeBasisesBinBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto binormals = arrayFn.array(&st);
		checkrst(st);

		checkrst(adaptiveBasisesBinormals.clear());

		for (const auto& binormal : binormals) {
			checkrst(adaptiveBasisesBinormals.append(binormal));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainAdaptiveBasisesNormals(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveeBasisesNorBlock };

		auto handle = plug.asMDataHandle(&st);
		checkrst(st);

		const MDataHandleGuard guard{ plug, handle };

		const auto data = handle.data();
		if (data.isNull()) {
			return MStatus::kFailure;
		}

		MFnPointArrayData arrayFn{ data, &st };
		checkrst(st);

		const auto normals = arrayFn.array(&st);
		checkrst(st);

		checkrst(adaptiveBasisesNormals.clear());

		for (const auto& normal : normals) {
			checkrst(adaptiveBasisesNormals.append(normal));
		}

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainSplineLineColor(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::splineLineColor };

		auto object = plug.asMObject(&st);
		checkrst(st);

		MFnNumericData color{ object, &st };
		checkrst(st);

		checkrst(color.getData(
			splineLineColor.r, 
			splineLineColor.g,
			splineLineColor.b)
		);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainSplineLineStyle(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::splineLineStyle };

		const auto style = plug.asShort(&st);
		checkrst(st);

		splineLineStyle = static_cast<MUIDrawManager::LineStyle>(style);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainSplineLineWidth(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::splineLineWidth };

		const auto width = plug.asFloat(&st);
		checkrst(st);

		splineLineWidth = width;

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainAdaptivePointsColor(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveSamplePointsColor };

		auto object = plug.asMObject(&st);
		checkrst(st);

		MFnNumericData color{ object, &st };
		checkrst(st);

		checkrst(color.getData(
			adaptivePointsColor.r,
			adaptivePointsColor.g,
			adaptivePointsColor.b)
		);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainOriginPointsSize(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::originPointSize };

		const auto size = plug.asFloat(&st);
		checkrst(st);

		originPointSize = size;

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainOriginPointsColor(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::originPointsColor };

		auto object = plug.asMObject(&st);
		checkrst(st);

		MFnNumericData color{ object, &st };
		checkrst(st);

		checkrst(color.getData(
			originPointsColor.r,
			originPointsColor.g,
			originPointsColor.b)
		);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainAdaptivePointsSize(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveSamplePointSize };

		const auto size = plug.asFloat(&st);
		checkrst(st);

		adaptivePointSize = size;

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainBoundingBoxesLineColor(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::boundingBoxesLineColor };

		auto object = plug.asMObject(&st);
		checkrst(st);

		MFnNumericData color{ object, &st };
		checkrst(st);

		checkrst(color.getData(
			boundingBoxesLineColor.r,
			boundingBoxesLineColor.g,
			boundingBoxesLineColor.b)
		);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainBoundingBoxesLineStyle(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::boundingBoxesLineStyle };

		const auto style = plug.asShort(&st);
		checkrst(st);

		boundingBoxesLineStyle = static_cast<MUIDrawManager::LineStyle>(style);

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainBoundingBoxesLineWidth(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::boundingBoxesLineWidth };

		const auto width = plug.asFloat(&st);
		checkrst(st);

		boundingBoxesLineWidth = width;

		return MStatus::kSuccess;
	}

	MStatus CatmullRomDraw::Data::obtainAdaptiveBasisesWidth(MObject drawNode)& {
		MStatus st;

		MPlug plug{ drawNode, CatmullRom::adaptiveeBasisesLineWidth };

		const auto width = plug.asFloat(&st);
		checkrst(st);

		adaptiveeBasisesLineWidth = width;

		return MStatus::kSuccess;
	}
}

namespace Cgrt
{
	CatmullRomDraw::CatmullRomDraw(const MObject& node) :
		MPxDrawOverride(node, nullptr)
	{}

	MPxDrawOverride* CatmullRomDraw::creator(const MObject& node) {
		return new CatmullRomDraw(node);
	}

	MHWRender::DrawAPI CatmullRomDraw::supportedDrawAPIs() const {
		return (
			MHWRender::kOpenGL |
			MHWRender::kDirectX11 |
			MHWRender::kOpenGLCoreProfile
		);
	}

	MUserData* CatmullRomDraw::prepareForDraw(
		const MDagPath& nodePath,
		const MDagPath& cameraPath,
		const MFrameContext& frameContext,
		MUserData* oldData)
	{
		auto data = static_cast<Data*>(oldData);

		if (!data) {
			data = new Data();
		}

		MStatus st;

		const auto drawNode = nodePath.node(&st);
		checkv(st);

		if (!st) {
			return data;
		}

		checkrdt(data->obtainAdaptiveSamplePoints(drawNode));
		checkrdt(data->obtainSplineOriginPoints(drawNode));
		checkrdt(data->obtainBoundingBoxesPoints(drawNode));
		checkrdt(data->obtainWorldUpAdaptiveSamplePoints(drawNode));
		checkrdt(data->obtainWorldUpSplineOriginPoints(drawNode));
		checkrdt(data->obtainAdaptiveBasisesTangents(drawNode));
		checkrdt(data->obtainAdaptiveBasisesBinormals(drawNode));
		checkrdt(data->obtainAdaptiveBasisesNormals(drawNode));

		checkrdt(data->obtainSplineLineColor(drawNode));
		checkrdt(data->obtainSplineLineStyle(drawNode));
		checkrdt(data->obtainSplineLineWidth(drawNode));

		checkrdt(data->obtainAdaptivePointsColor(drawNode));
		checkrdt(data->obtainAdaptivePointsSize(drawNode));

		checkrdt(data->obtainOriginPointsColor(drawNode));
		checkrdt(data->obtainOriginPointsSize(drawNode));

		checkrdt(data->obtainBoundingBoxesLineColor(drawNode));
		checkrdt(data->obtainBoundingBoxesLineStyle(drawNode));
		checkrdt(data->obtainBoundingBoxesLineWidth(drawNode));

		checkrdt(data->obtainAdaptiveBasisesWidth(drawNode));
		return data;
	}

	bool CatmullRomDraw::hasUIDrawables() const noexcept {
		return true;
	}

	void CatmullRomDraw::addUIDrawables(
		const MDagPath& nodePath, 
		MUIDrawManager& drawManager,
		const MFrameContext& frameContext, 
		const MUserData* data)
	{
		if (!data) {
			return;
		}

		const auto thisdata = static_cast<const CatmullRomDraw::Data*>(data);

		drawManager.beginDrawable(MUIDrawManager::Selectability::kNonSelectable);

		drawSpline(drawManager, thisdata);
		drawAdaptivePoints(drawManager, thisdata);
		drawOriginPoints(drawManager, thisdata);
		drawBoundingBoxes(drawManager, thisdata);
		drawWorldUpSpline(drawManager, thisdata);
		drawWorldUpOriginPoints(drawManager, thisdata);
		drawAdaptiveBasises(drawManager, thisdata);

		drawManager.endDrawable();
	}

	bool CatmullRomDraw::isBounded(
		const MDagPath& nodePath,
		const MDagPath& cameraPath) const noexcept 
	{
		return true;
	}

	void CatmullRomDraw::drawSpline(
		MUIDrawManager& drawManager, 
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setColor(data->splineLineColor);
		drawManager.setLineWidth(data->splineLineWidth);
		drawManager.setLineStyle(data->splineLineStyle);
		drawManager.lineStrip(data->adaptiveSamplePoints, false);
	}

	void CatmullRomDraw::drawAdaptivePoints(
		MUIDrawManager& drawManager, 
		const CatmullRomDraw::Data* data)& 
	{
		drawManager.setColor(data->adaptivePointsColor);
		drawManager.setPointSize(data->adaptivePointSize);
		drawManager.points(data->adaptiveSamplePoints, false);
	}
	
	void CatmullRomDraw::drawOriginPoints(
		MUIDrawManager& drawManager,
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setColor(data->originPointsColor);
		drawManager.setPointSize(data->originPointSize);
		drawManager.points(data->originPoints, false);
	}

	void CatmullRomDraw::drawBoundingBoxes(
		MUIDrawManager& drawManager,
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setColor(data->boundingBoxesLineColor);
		drawManager.setLineWidth(data->boundingBoxesLineWidth);
		drawManager.setLineStyle(data->boundingBoxesLineStyle);
		drawManager.lineList(data->boundingBoxesPoints, false);
	}

	void CatmullRomDraw::drawWorldUpSpline(
		MUIDrawManager& drawManager,
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setColor(data->splineLineColor);
		drawManager.setLineWidth(data->splineLineWidth);
		drawManager.setLineStyle(data->splineLineStyle);
		drawManager.lineStrip(data->worldUpAdaptiveSamplePoints, false);
	}
	
	void CatmullRomDraw::drawWorldUpOriginPoints(
		MUIDrawManager& drawManager,
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setColor(data->originPointsColor);
		drawManager.setPointSize(data->originPointSize);
		drawManager.points(data->worldUpOriginPoints, false);
	}

	void CatmullRomDraw::drawAdaptiveBasises(
		MUIDrawManager& drawManager,
		const CatmullRomDraw::Data* data)&
	{
		drawManager.setLineWidth(data->adaptiveeBasisesLineWidth);
		drawManager.setLineStyle(MUIDrawManager::kSolid);

		drawManager.setColor(MColor{ 0.0f, 0.0f, 1.0f, 1.0f });
		drawManager.lineList(data->adaptiveBasisesTangents, false);

		drawManager.setColor(MColor{ 1.0f, 0.0f, 0.0f, 1.0f });
		drawManager.lineList(data->adaptiveBasisesBinormals, false);

		drawManager.setColor(MColor{ 0.0f, 1.0f, 0.0f, 1.0f });
		drawManager.lineList(data->adaptiveBasisesNormals, false);
	}
}