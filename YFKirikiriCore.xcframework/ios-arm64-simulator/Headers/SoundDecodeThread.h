//---------------------------------------------------------------------------
/*
	TVP2 ( T Visual Presenter 2 )  A script authoring tool
	Copyright (C) 2000 W.Dee <dee@kikyou.info> and contributors

	See details of license at "license.txt"
*/
//---------------------------------------------------------------------------
// Sound Decode Thead for QueueSoundBuffer
//---------------------------------------------------------------------------
#ifndef __SOUND_DECODE_THREAD_H__
#define __SOUND_DECODE_THREAD_H__

#include "ThreadIntf.h"

class tTJSNI_QueueSoundBuffer;
class tTVPSoundDecodeThread : public tTVPThread
{
	tTJSNI_QueueSoundBuffer * Owner;
	tTJSCriticalSection OneLoopCS;
	bool Running = false;
	tjs_int64 DecodedSamples;

public:
	tTVPSoundDecodeThread(tTJSNI_QueueSoundBuffer * owner);
	~tTVPSoundDecodeThread();

	void Execute(void);

	// Stop consuming completions and wait for in-flight decode work.
	void Interrupt();
	// デコード処理を開始する
	void StartDecoding( tjs_int64 predecoded );
};


#endif // __SOUND_DECODE_THREAD_H__