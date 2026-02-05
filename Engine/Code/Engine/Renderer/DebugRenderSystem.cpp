#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Stopwatch.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/DevConsole.hpp"
#include <mutex>

//--------------------------------------------------------------------------------------------
enum class DebugObjectType
{
	UNKNOWN = -1,
	WIRE_SPHERE,
	WIRE_CYLINDER,
	LINE,
	POINT,
	ARROW,
	SCREEN_TEXT,
	WORLD_TEXT,
	BILLBOARD_TEXT,
	BOX,
	WORLD_BASIS,
};

//--------------------------------------------------------------------------------------------
struct DebugRenderObject
{
	DebugRenderMode m_mode = DebugRenderMode::ALWAYS;
	DebugObjectType m_type = DebugObjectType::UNKNOWN;
	VertexArray		m_verts;
	Rgba8			m_startColor = Rgba8::WHITE;
	Rgba8			m_endColor = Rgba8::WHITE;
	Stopwatch		m_stopwatch;
	Vec3			m_worldPos;
};

struct DebugRenderMessage
{
	Rgba8		m_startColor;
	Rgba8		m_endColor;
	bool		m_isOneFrame = false;
	Stopwatch	m_stopwatch;
	VertexArray	m_verts;
};

//--------------------------------------------------------------------------------------------
struct DebugRenderSystem
{
public:
	Renderer*						m_renderer = nullptr;
	bool							m_isHidden = false;
	Clock							m_clock;
	BitmapFont*						m_font;

	//#ToDo support a limited number of objects or clean up these lists in some fashion
	std::vector<DebugRenderObject>	m_worldObjects;
	std::mutex						m_worldObjectMutex;

	std::vector<DebugRenderObject>	m_screenObjects;
	std::mutex						m_screenObjectMutex;

	std::vector<DebugRenderObject>	m_oneFrameWorldObjects;
	std::mutex						m_oneFrameWorldMutex;

	std::vector<DebugRenderObject>	m_oneFrameScreenObjects;
	std::mutex						m_oneFrameScreenMutex;

	std::vector<DebugRenderMessage> m_messages;
	std::mutex						m_messageMutex;
};

//--------------------------------------------------------------------------------------------
static DebugRenderSystem s_debugRenderSystem;

//--------------------------------------------------------------------------------------------
// general helper functions declarations
//--------------------------------------------------------------------------------------------
void RenderDebugObject( DebugRenderObject object, DebugObjectType type );
void RenderMessages();
void RenderXrayMode( DebugRenderObject object, FillMode fillmode, Rgba8 const& color );
void AddObjectToDebugRenderSystem( DebugRenderObject object, float duration, bool isScreenObject = false );
void AddObjectToScreenArray(DebugRenderObject object, float duration );
void AddObjectToWorldArray( DebugRenderObject object, float duration );
void RenderMessage( DebugRenderMessage const& messageObj, Vec2 const& textMins );


//--------------------------------------------------------------------------------------------
bool DebugRenderToggle( EventArgs& args )
{
	UNUSED(args);
	s_debugRenderSystem.m_isHidden = !s_debugRenderSystem.m_isHidden;
	return true;
}

//--------------------------------------------------------------------------------------------
bool DebugRenderClearEvent(EventArgs& args)
{
	UNUSED(args);
	DebugRenderClear();
	return true;
}
//--------------------------------------------------------------------------------------------
void DebugRenderSystemStartup(DebugRenderConfig const& config)
{
	s_debugRenderSystem.m_clock.SetParent(Clock::GetSystemClock());
	s_debugRenderSystem.m_renderer = config.m_renderer;
	s_debugRenderSystem.m_isHidden = config.m_startHidden;
	std::string fontPath = g_gameConfigBlackBoard.GetValue("defaultFont","Data/Fonts/SquirrelFixedFont");
	s_debugRenderSystem.m_font = config.m_renderer->CreateOrGetBitmapFont(fontPath.c_str());

	SubscribeEventCallbackFunction("debugrenderclear", DebugRenderClearEvent);
	SubscribeEventCallbackFunction("debugrendertoggle", DebugRenderToggle);
}

//--------------------------------------------------------------------------------------------
void DebugRenderSystemShutDown()
{

}

//--------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	s_debugRenderSystem.m_isHidden = false;
}

//--------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	s_debugRenderSystem.m_isHidden = true;
}

//--------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	s_debugRenderSystem.m_worldObjectMutex.lock();
	s_debugRenderSystem.m_worldObjects.clear();
	s_debugRenderSystem.m_worldObjectMutex.unlock();

	s_debugRenderSystem.m_screenObjectMutex.lock();
	s_debugRenderSystem.m_screenObjects.clear();
	s_debugRenderSystem.m_screenObjectMutex.unlock();

	s_debugRenderSystem.m_messageMutex.lock();
	s_debugRenderSystem.m_messages.clear();
	s_debugRenderSystem.m_messageMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void DebugRenderSetParentClock(Clock& parent)
{
	s_debugRenderSystem.m_clock.SetParent( parent );
}

//--------------------------------------------------------------------------------------------
void DebugRenderSetClockDilation(double dilation)
{
	s_debugRenderSystem.m_clock.SetTimeDilation( dilation );
}

//--------------------------------------------------------------------------------------------
Clock const& DebugRenderGetClock()
{
	return s_debugRenderSystem.m_clock;
}

//--------------------------------------------------------------------------------------------
void DebugRenderBeginFrame()
{

}

//--------------------------------------------------------------------------------------------
void DebugRenderWorld(Camera const& camera)
{
	if ( s_debugRenderSystem.m_isHidden )
	{
		return;
	}

	Renderer* renderer = s_debugRenderSystem.m_renderer;
	renderer->BeginCamera(camera);
	renderer->BindShader(nullptr);

	s_debugRenderSystem.m_worldObjectMutex.lock();
	std::vector<DebugRenderObject> const& worldObjects = s_debugRenderSystem.m_worldObjects;

	for ( int objIdx = 0; objIdx < worldObjects.size(); objIdx++)
	{
		DebugRenderObject const& object = worldObjects[objIdx];
		if ( !object.m_stopwatch.HasDurationElapsed() )
		{
			RenderDebugObject( object, object.m_type );
		}
	}
	s_debugRenderSystem.m_worldObjectMutex.unlock();


	s_debugRenderSystem.m_oneFrameWorldMutex.lock();
	std::vector<DebugRenderObject> const& worldObjects2 = s_debugRenderSystem.m_oneFrameWorldObjects;

	for(int objIdx = 0; objIdx < worldObjects2.size(); objIdx++)
	{
		DebugRenderObject const& object = worldObjects2[objIdx];
		if(!object.m_stopwatch.HasDurationElapsed())
		{
			RenderDebugObject(object,object.m_type);
		}
	}
	s_debugRenderSystem.m_oneFrameWorldMutex.unlock();

	renderer->EndCamera(camera);
}

//--------------------------------------------------------------------------------------------
void DebugRenderScreen(Camera const& camera)
{
	if (s_debugRenderSystem.m_isHidden)
	{
		return;
	}
	Renderer* renderer = s_debugRenderSystem.m_renderer;
	renderer->BeginCamera( camera );

	s_debugRenderSystem.m_screenObjectMutex.lock();
	std::vector<DebugRenderObject> const& screenObjects = s_debugRenderSystem.m_screenObjects;

	for ( int objIdx = 0; objIdx < screenObjects.size(); objIdx++)
	{
		DebugRenderObject const& object = screenObjects[objIdx];
		if (!object.m_stopwatch.HasDurationElapsed())
		{
			RenderDebugObject( object, object.m_type );
		}
	}
	s_debugRenderSystem.m_screenObjectMutex.unlock();

	s_debugRenderSystem.m_oneFrameScreenMutex.lock();
	std::vector<DebugRenderObject> const& screenObjects2 = s_debugRenderSystem.m_oneFrameScreenObjects;

	for(int objIdx = 0; objIdx < screenObjects2.size(); objIdx++)
	{
		DebugRenderObject const& object = screenObjects2[objIdx];
		if(!object.m_stopwatch.HasDurationElapsed())
		{
			RenderDebugObject(object,object.m_type);
		}
	}
	s_debugRenderSystem.m_oneFrameScreenMutex.unlock();

	RenderMessages();

	renderer->EndCamera(camera);
}

//--------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{
	s_debugRenderSystem.m_oneFrameScreenMutex.lock();
	s_debugRenderSystem.m_oneFrameScreenObjects.clear();
	s_debugRenderSystem.m_oneFrameScreenMutex.unlock();

	s_debugRenderSystem.m_oneFrameWorldMutex.lock();
	s_debugRenderSystem.m_oneFrameWorldObjects.clear();
	s_debugRenderSystem.m_oneFrameWorldMutex.unlock();

	s_debugRenderSystem.m_messageMutex.lock();
	std::vector<DebugRenderMessage>& debugMessages = s_debugRenderSystem.m_messages;
	for (int messageIdx = 0; messageIdx < (int)debugMessages.size(); messageIdx++)
	{
		DebugRenderMessage const& message = debugMessages[messageIdx];
		if (message.m_isOneFrame || message.m_stopwatch.HasDurationElapsed())
		{
			debugMessages.erase(debugMessages.begin() + messageIdx);
			messageIdx--;
		}
	}
	s_debugRenderSystem.m_messageMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldPoint(Vec3 const& pos, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject worldPoint;
	worldPoint.m_startColor = startColor;
	worldPoint.m_endColor = endColor;
	worldPoint.m_mode = mode;
	worldPoint.m_type = DebugObjectType::POINT;

	AddVertsForSphere3D(worldPoint.m_verts, pos, .1f, 8, 8);

	AddObjectToDebugRenderSystem(worldPoint, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldLine(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject worldLine;
	worldLine.m_mode = mode;
	worldLine.m_startColor = startColor;
	worldLine.m_endColor = endColor;
	worldLine.m_type = DebugObjectType::LINE;
	
	AddVertsForOrientedCylinder(worldLine.m_verts, start, end, radius, Rgba8::WHITE, AABB2::ZERO_TO_ONE, 4);

	AddObjectToDebugRenderSystem(worldLine, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldWireCylinder(Vec3 const& base, Vec3 const& top, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject worldCylinder;
	worldCylinder.m_mode = mode;
	worldCylinder.m_startColor = startColor;
	worldCylinder.m_endColor = endColor;
	worldCylinder.m_type = DebugObjectType::WIRE_CYLINDER;

	AddVertsForOrientedCylinder(worldCylinder.m_verts, base, top, radius);

	AddObjectToDebugRenderSystem(worldCylinder, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere(Vec3 const& center, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject worldSphere;
	worldSphere.m_mode = mode;
	worldSphere.m_startColor = startColor;
	worldSphere.m_endColor = endColor;
	worldSphere.m_type = DebugObjectType::WIRE_SPHERE;

	AddVertsForSphere3D( worldSphere.m_verts, center, radius, 16, 8 );

	AddObjectToDebugRenderSystem(worldSphere, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldArrow(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& baseColor, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject arrow;
	arrow.m_type = DebugObjectType::ARROW;
	arrow.m_startColor = startColor;
	arrow.m_endColor = endColor;
	arrow.m_mode = mode;

	AddVertsForArrow3D(arrow.m_verts, start, end, radius * 1.5f, radius, baseColor );

	AddObjectToDebugRenderSystem(arrow, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldBox(AABB3 const& bounds, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject box;
	box.m_startColor = startColor;
	box.m_endColor = endColor;
	box.m_mode = mode;

	AddVertsForAABB3D( box.m_verts, bounds );

	AddObjectToDebugRenderSystem(box, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldBasis(Mat44 const& basis, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode, float size /*= 1.f*/)
{
	DebugRenderObject worldBasis;
	worldBasis.m_type = DebugObjectType::WORLD_BASIS;
	worldBasis.m_startColor = startColor;
	worldBasis.m_endColor = endColor;
	worldBasis.m_mode = mode;

	Vec3 startPos = basis.GetTranslation3D();
	Vec3 iBasis = basis.GetIBasis3D() * size;
	Vec3 jBasis = basis.GetJBasis3D() * size;
	Vec3 kBasis = basis.GetKBasis3D() * size;

	float arrowSize = 0.15f * size;
	float thickness = 0.08f * size;

	//iBasis
	AddVertsForArrow3D( worldBasis.m_verts, startPos, startPos + iBasis, arrowSize, thickness, Rgba8::RED );
	//jBasis
	AddVertsForArrow3D(worldBasis.m_verts,startPos,startPos + jBasis,arrowSize,thickness, Rgba8::GREEN);
	//kBasis
	AddVertsForArrow3D(worldBasis.m_verts,startPos,startPos + kBasis,arrowSize,thickness, Rgba8::BLUE);

	AddObjectToDebugRenderSystem(worldBasis, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldText(std::string const& text, Mat44 const& transform, float textHeight, Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject textObj;
	textObj.m_startColor = startColor;
	textObj.m_endColor = endColor;
	textObj.m_mode = mode;
	textObj.m_type = DebugObjectType::WORLD_TEXT;

	AABB2 textBounds;
	textBounds.m_mins = Vec2::ZERO;
	textBounds.m_maxs = Vec2::ZERO;

	s_debugRenderSystem.m_font->AddVertsForTextInBox2D( textObj.m_verts, textBounds, textHeight, text, Rgba8::WHITE, 0.6f, alignment, TextBoxMode::OVERRUN );

	Mat44 textToWorld;
	textToWorld.Append(transform);
	//Add Verts for Text in box adds it in the XY plane with 'z' as it's forward, y as it's up, and x as it's 'left'
	//we need to do a change of basis to get it our world basis with x forward, y left, and z up
	//so we do the following:
	textToWorld.Append( Mat44(Vec3( 0.f, 1.f, 0.f ), Vec3( 0.f, 0.f, 1.f ), Vec3( 1.f, 0.f, 0.f ), Vec3::ZERO) ); 

	TransformVertexArray3D(textObj.m_verts, textToWorld);

	AddObjectToDebugRenderSystem(textObj, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText(std::string const& text, Vec3 const& origin, float textHeight, Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugRenderObject billBoardObj;
	billBoardObj.m_startColor = startColor;
	billBoardObj.m_endColor = endColor;
	billBoardObj.m_mode = mode;
	billBoardObj.m_type = DebugObjectType::BILLBOARD_TEXT;
	billBoardObj.m_worldPos = origin;
	
	AABB2 textBounds;
	textBounds.m_mins = Vec2::ZERO;
	textBounds.m_maxs = Vec2::ZERO;

	s_debugRenderSystem.m_font->AddVertsForTextInBox2D( billBoardObj.m_verts, textBounds, textHeight, text, Rgba8::WHITE, 0.6f, alignment, TextBoxMode::OVERRUN );

	Mat44 textToWorld;
	textToWorld.SetIJKT3D( Vec3( 0.f, 1.f, 0.f ), Vec3( 0.f, 0.f, 1.f ), Vec3( 1.f, 0.f, 0.f ), Vec3::ZERO);
	TransformVertexArray3D( billBoardObj.m_verts, textToWorld );

	AddObjectToDebugRenderSystem(billBoardObj, duration);
}

//--------------------------------------------------------------------------------------------
void DebugAddScreenText(std::string const& text,  Vec2 const& position,  float duration,  Vec2 const& alignment,  float size,  Rgba8 const& startColor,  Rgba8 const& endColor)
{
	DebugRenderObject textObj;
	textObj.m_startColor = startColor;
	textObj.m_endColor = endColor;
	textObj.m_type = DebugObjectType::SCREEN_TEXT;

	AABB2 box;
	box.m_mins = position;
	box.m_maxs = position;

	s_debugRenderSystem.m_font->AddVertsForTextInBox2D(textObj.m_verts, box, size, text, Rgba8::WHITE, 0.6f, alignment, TextBoxMode::OVERRUN);

	AddObjectToDebugRenderSystem(textObj, duration, true);
}

//--------------------------------------------------------------------------------------------
void DebugAddMessage( std::string const& text,  float duration,  Rgba8 const& startColor,  Rgba8 const& endColor )
{
	float messageTextSize = g_gameConfigBlackBoard.GetValue("defualtMessageFontSize", 25.f);
	DebugRenderMessage messageObj;

	messageObj.m_startColor = startColor;
	messageObj.m_endColor = endColor;
	if (duration == 0.f)
	{
		messageObj.m_isOneFrame = true;
	}
	else if ( duration > 0.f )
	{
		messageObj.m_stopwatch.Start( &s_debugRenderSystem.m_clock, duration );
	}

	s_debugRenderSystem.m_font->AddVertsForText2D(messageObj.m_verts, Vec2::ZERO, messageTextSize, text, Rgba8::WHITE, 0.6f );

	s_debugRenderSystem.m_messageMutex.lock();
	s_debugRenderSystem.m_messages.push_back(messageObj);
	s_debugRenderSystem.m_messageMutex.unlock();
}


//--------------------------------------------------------------------------------------------
// Helper function definitions
//--------------------------------------------------------------------------------------------
void RenderDebugObject( DebugRenderObject object , DebugObjectType type)
{
	Renderer* renderer = s_debugRenderSystem.m_renderer;
	Rgba8 renderColor = Rgba8::InterpolateColor(object.m_startColor,object.m_endColor,object.m_stopwatch.GetElapsedFraction());
	Texture* objectTexture = nullptr;

	FillMode fillMode = FillMode::SOLID;
	CullMode cullMode = CullMode::BACK;
	Mat44 modelMatrix;
	switch(type)
	{
		case DebugObjectType::WIRE_SPHERE:		fillMode = FillMode::WIREFRAME;		break;
		case DebugObjectType::BOX:				fillMode = FillMode::SOLID;			break;
		case DebugObjectType::WIRE_CYLINDER:	fillMode = FillMode::WIREFRAME;		break;
		case DebugObjectType::LINE:				fillMode = FillMode::SOLID;			break;
		case DebugObjectType::ARROW:			fillMode = FillMode::SOLID;			break;
		case DebugObjectType::WORLD_BASIS:		fillMode = FillMode::SOLID;			break;
		case DebugObjectType::POINT:			fillMode = FillMode::SOLID;			break;

		case DebugObjectType::SCREEN_TEXT:		
		{
			fillMode = FillMode::SOLID;
			objectTexture = &s_debugRenderSystem.m_font->GetTexture();
			renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);
			break;
		}		
		case DebugObjectType::WORLD_TEXT:
		{
			fillMode = FillMode::SOLID;
			objectTexture = &s_debugRenderSystem.m_font->GetTexture();
			renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);
			cullMode = CullMode::NONE;
			break;
		}

		case DebugObjectType::BILLBOARD_TEXT:
		{
			fillMode = FillMode::SOLID;
			objectTexture = &s_debugRenderSystem.m_font->GetTexture();
			cullMode = CullMode::NONE;
			Mat44 cameraModel = renderer->GetCurrentCamera().GetCameraModelMatrix();
			modelMatrix.SetTranslation3D(object.m_worldPos);
			modelMatrix.Append(Mat44(-cameraModel.GetIBasis3D(), -cameraModel.GetJBasis3D(), cameraModel.GetKBasis3D(), Vec3::ZERO));
			renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);
			break;
		}

		default: ERROR_RECOVERABLE("WARNING: tried to draw unsupported debug object") break; 
	}

	renderer->SetModelMatrix(modelMatrix);
	switch(object.m_mode)
	{
		case DebugRenderMode::XRAY:
		{
			RenderXrayMode(object, fillMode, renderColor);
			renderer->SetDepthStencilState(DepthTest::LESSEQUAL, true);
			break;
		}
		case DebugRenderMode::ALWAYS:
		{
			renderer->SetDepthStencilState(DepthTest::ALWAYS, false);
			break;
		}
		case DebugRenderMode::USEDEPTH:
		{
			renderer->SetDepthStencilState(DepthTest::LESSEQUAL, true);
		}
	}

	renderer->SetRasterizerState(cullMode,fillMode,WindingOrder::COUNTERCLOCKWISE);
	renderer->SetModelColor(renderColor);
	//Note may have to change sampler state if we are rendering text/screen objects in general?
	renderer->SetBlendMode(BlendMode::ALPHA);
	renderer->BindTexture(objectTexture);
	renderer->DrawVertexArray(object.m_verts);
}

//--------------------------------------------------------------------------------------------
void RenderXrayMode(DebugRenderObject object, FillMode fillmode, Rgba8 const& color)
{
	Renderer* renderer = s_debugRenderSystem.m_renderer;
	Rgba8 xrayColor = color;

	xrayColor.a = 127;

	renderer->SetRasterizerState( CullMode::BACK, fillmode, WindingOrder::COUNTERCLOCKWISE );
	renderer->SetDepthStencilState( DepthTest::ALWAYS, false );
	renderer->SetModelColor( xrayColor );
	renderer->SetBlendMode(BlendMode::ALPHA);
	renderer->BindTexture(nullptr);
	renderer->DrawVertexArray( object.m_verts );
}

//--------------------------------------------------------------------------------------------
void AddObjectToDebugRenderSystem(DebugRenderObject object,float duration,bool isScreenObject)
{
	if (isScreenObject)
	{
		AddObjectToScreenArray( object, duration );
	}
	else
	{
		AddObjectToWorldArray( object, duration );
	}
}

//--------------------------------------------------------------------------------------------
void AddObjectToScreenArray(DebugRenderObject object,float duration)
{
	if (duration == 0.f)
	{
		s_debugRenderSystem.m_oneFrameScreenMutex.lock();
		s_debugRenderSystem.m_oneFrameScreenObjects.push_back(object);
		s_debugRenderSystem.m_oneFrameScreenMutex.unlock();
	}
	else if (duration > 0.f)
	{
		object.m_stopwatch.Start( &s_debugRenderSystem.m_clock, duration );
		s_debugRenderSystem.m_screenObjectMutex.lock();
		s_debugRenderSystem.m_screenObjects.push_back(object);
		s_debugRenderSystem.m_screenObjectMutex.unlock();
	}
	else
	{
		s_debugRenderSystem.m_screenObjectMutex.lock();
		s_debugRenderSystem.m_screenObjects.push_back(object);
		s_debugRenderSystem.m_screenObjectMutex.unlock();
	}
}

//--------------------------------------------------------------------------------------------
void AddObjectToWorldArray(DebugRenderObject object,float duration)
{
	if(duration == 0.f)
	{
		s_debugRenderSystem.m_oneFrameWorldMutex.lock();
		s_debugRenderSystem.m_oneFrameWorldObjects.push_back(object);
		s_debugRenderSystem.m_oneFrameWorldMutex.unlock();
	} 
	else if(duration > 0.f)
	{
		object.m_stopwatch.Start(&s_debugRenderSystem.m_clock,duration);
		s_debugRenderSystem.m_worldObjectMutex.lock();
		s_debugRenderSystem.m_worldObjects.push_back(object);
		s_debugRenderSystem.m_worldObjectMutex.unlock();
	}
	else
	{
		s_debugRenderSystem.m_worldObjectMutex.lock();
		s_debugRenderSystem.m_worldObjects.push_back(object);
		s_debugRenderSystem.m_worldObjectMutex.unlock();
	}
}

//--------------------------------------------------------------------------------------------
void RenderMessages()
{
	float cameraMaxY = s_debugRenderSystem.m_renderer->GetCurrentCamera().GetOrthoTopRight().y;
	float cameraMinX = s_debugRenderSystem.m_renderer->GetCurrentCamera().GetOrthoBottomLeft().x;
	float textHeight = g_gameConfigBlackBoard.GetValue("defualtMessageFontSize",25.f);
	int numMessagesRendered = 0;

	s_debugRenderSystem.m_messageMutex.lock();
	std::vector<DebugRenderMessage> const& debugMessages = s_debugRenderSystem.m_messages;
	int numMessages = (int)debugMessages.size();
	//render all the non-1 frame messages first
	for(int messageIdx = 0; messageIdx < debugMessages.size(); messageIdx++)
	{
		if(!debugMessages[messageIdx].m_isOneFrame)
		{
			float yMin = cameraMaxY - ((numMessages - numMessagesRendered) * textHeight);
			RenderMessage(debugMessages[messageIdx],Vec2(cameraMinX,yMin));
			numMessagesRendered++;
		}
	}

	//render all the 1-frame messages second
	for (int messageIdx = 0; messageIdx < debugMessages.size(); messageIdx++)
	{
		if ( debugMessages[messageIdx].m_isOneFrame )
		{
			float yMin = cameraMaxY - ((numMessages - numMessagesRendered) * textHeight);
			RenderMessage( debugMessages[messageIdx] , Vec2(cameraMinX, yMin) );
			numMessagesRendered++;
		}
	}
	s_debugRenderSystem.m_messageMutex.unlock();
}

void RenderMessage( DebugRenderMessage const& messageObj, Vec2 const& textMins )
{
	Renderer* renderer = s_debugRenderSystem.m_renderer;
	Rgba8 renderColor = Rgba8::InterpolateColor(messageObj.m_startColor, messageObj.m_endColor, messageObj.m_stopwatch.GetElapsedFraction());
	VertexArray tempVerts;
	for (int vertIdx = 0; vertIdx < messageObj.m_verts.size(); vertIdx++)
	{
		tempVerts.push_back(messageObj.m_verts[vertIdx]);
	}

	TransformVertexArrayXY3D((int)tempVerts.size(), tempVerts.data(), 1.f, 0.f, textMins);

	renderer->SetDepthStencilState(DepthTest::ALWAYS, false);
	renderer->SetRasterizerState(CullMode::NONE,FillMode::SOLID,WindingOrder::COUNTERCLOCKWISE);
	renderer->SetModelColor(renderColor);
	renderer->SetModelMatrix(Mat44());
	//Note may have to change sampler state if we are rendering text/screen objects in general?
	renderer->SetBlendMode(BlendMode::ALPHA);
	renderer->BindTexture( &s_debugRenderSystem.m_font->GetTexture() );
	renderer->DrawVertexArray(tempVerts);
}