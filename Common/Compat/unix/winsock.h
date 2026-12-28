/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2026 Stephan Vedder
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

// <winsock.h> of Windows, for Unix: the BSD sockets under the names of Winsock. The errors are
// those of errno.

#ifndef WINSOCK_COMPAT_H
#define WINSOCK_COMPAT_H

#include <windows.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

typedef int SOCKET;
typedef struct sockaddr SOCKADDR;
typedef struct sockaddr *LPSOCKADDR;
typedef struct sockaddr_in SOCKADDR_IN;
typedef struct in_addr IN_ADDR;
typedef struct hostent HOSTENT;
typedef struct hostent *LPHOSTENT;
typedef struct timeval TIMEVAL;

#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#ifndef closesocket	// as gsplatformsocket.h of the GameSpy SDK
#define closesocket close
#endif
#ifndef ioctlsocket
#define ioctlsocket ioctl
#endif

// Winsock takes the lengths as int.
inline int getsockname(SOCKET s, struct sockaddr *name, int *length)
{
	socklen_t size = *length;
	const int result = ::getsockname(s, name, &size);
	*length = (int)size;
	return result;
}
inline int recvfrom(SOCKET s, void *buffer, int count, int flags, struct sockaddr *from, int *length)
{
	socklen_t size = *length;
	const int result = (int)::recvfrom(s, buffer, count, flags, from, &size);
	*length = (int)size;
	return result;
}
inline int getsockopt(SOCKET s, int level, int name, void *value, int *length)
{
	socklen_t size = *length;
	const int result = ::getsockopt(s, level, name, value, &size);
	*length = (int)size;
	return result;
}

typedef struct WSAData {
	WORD wVersion;
	WORD wHighVersion;
} WSADATA;
inline int WSAStartup(WORD version, WSADATA *data)
{
	data->wVersion = data->wHighVersion = version;
	return 0;
}
inline int WSACleanup(void) { return 0; }
inline int WSAGetLastError(void) { return errno; }

#define WSAEINTR EINTR
#define WSAEBADF EBADF
#define WSAEACCES EACCES
#define WSAEFAULT EFAULT
#define WSAEINVAL EINVAL
#define WSAEMFILE EMFILE
#define WSAEWOULDBLOCK EWOULDBLOCK
#define WSAEINPROGRESS EINPROGRESS
#define WSAEALREADY EALREADY
#define WSAENOTSOCK ENOTSOCK
#define WSAEDESTADDRREQ EDESTADDRREQ
#define WSAEMSGSIZE EMSGSIZE
#define WSAEPROTOTYPE EPROTOTYPE
#define WSAENOPROTOOPT ENOPROTOOPT
#define WSAEPROTONOSUPPORT EPROTONOSUPPORT
#define WSAESOCKTNOSUPPORT ESOCKTNOSUPPORT
#define WSAEOPNOTSUPP EOPNOTSUPP
#define WSAEPFNOSUPPORT EPFNOSUPPORT
#define WSAEAFNOSUPPORT EAFNOSUPPORT
#define WSAEADDRINUSE EADDRINUSE
#define WSAEADDRNOTAVAIL EADDRNOTAVAIL
#define WSAENETDOWN ENETDOWN
#define WSAENETUNREACH ENETUNREACH
#define WSAENETRESET ENETRESET
#define WSAECONNABORTED ECONNABORTED
#define WSAECONNRESET ECONNRESET
#define WSAENOBUFS ENOBUFS
#define WSAEISCONN EISCONN
#define WSAENOTCONN ENOTCONN
#define WSAESHUTDOWN ESHUTDOWN
#define WSAETOOMANYREFS ETOOMANYREFS
#define WSAETIMEDOUT ETIMEDOUT
#define WSAECONNREFUSED ECONNREFUSED
#define WSAELOOP ELOOP
#define WSAENAMETOOLONG ENAMETOOLONG
#define WSAEHOSTDOWN EHOSTDOWN
#define WSAEHOSTUNREACH EHOSTUNREACH
#define WSAENOTEMPTY ENOTEMPTY
#define WSAEUSERS EUSERS
#define WSAEDQUOT EDQUOT
#define WSAESTALE ESTALE
#define WSAEREMOTE EREMOTE
// Errors that only Winsock has.
#define WSABASEERR 10000
#define WSAEPROCLIM 10067
#define WSASYSNOTREADY 10091
#define WSAVERNOTSUPPORTED 10092
#define WSANOTINITIALISED 10093
#define WSAEDISCON 10101
#define WSAHOST_NOT_FOUND 11001
#define WSATRY_AGAIN 11002
#define WSANO_RECOVERY 11003
#define WSANO_DATA 11004

#endif // WINSOCK_COMPAT_H
