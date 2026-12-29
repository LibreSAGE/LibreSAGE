/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/


#include "streamer.h"
#ifdef _WIN32
  #include <windows.h>
#endif



Streamer::Streamer() : streambuf(), Output_Device(NULL)
{
  setp(Buffer,Buffer+STREAMER_BUFSIZ);
}

Streamer::~Streamer()
{
}

int Streamer::setOutputDevice(OutputDevice *device)
{
  Output_Device=device;
  return(0);
}

// Flush the buffer and make more room if needed
int Streamer::overflow(int c)
{
  if (c==EOF)
    return(sync());
  if ((pptr() >= epptr()) && (sync()==EOF))
    return(EOF);
  *pptr()=(char)c;
  pbump(1);
  if ((pptr() >= epptr()) && (sync()==EOF))
    return(EOF);
  return(c);
}

// This is a write only stream, this should never happen
int Streamer::underflow(void)
{
  return(EOF);
}

int Streamer::sync()
{
  if (pptr()<=pbase()) {
    return(0);
  }

  int wlen=(int)(pptr()-pbase());

  if (Output_Device)
  {
    Output_Device->print(pbase(),wlen);
  }

  setp(Buffer,Buffer+STREAMER_BUFSIZ);
  return(0);
}

