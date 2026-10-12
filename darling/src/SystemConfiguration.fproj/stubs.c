#include <SystemConfiguration/SystemConfiguration.h>
#include <SystemConfiguration/SCNetworkConfiguration.h>

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <pthread.h>
#include <CoreFoundation/CFRuntime.h>

#define STUB() printf("STUB %s\n", __func__)

const CFStringRef kSCDynamicStoreUseSessionKeys = CFSTR("UseSessionKeys");

CFTypeID SCNetworkConnectionGetTypeID(void)
{
    STUB();
	return 0;
}

Boolean SCNetworkConnectionScheduleWithRunLoop(SCNetworkConnectionRef ref, CFRunLoopRef rl, CFStringRef rlMode)
{
    STUB();
	return 0;
}

Boolean SCNetworkConnectionUnscheduleFromRunLoop(SCNetworkConnectionRef ref, CFRunLoopRef rl, CFStringRef rlMode)
{
    STUB();
	return 0;
}

Boolean SCNetworkConnectionStop(SCNetworkConnectionRef ref, Boolean force)
{
    STUB();
	return 0;
}

Boolean SCNetworkConnectionStart(SCNetworkConnectionRef ref, CFDictionaryRef userOptions, Boolean linger)
{
    STUB();
	return 0;
}

Boolean
SCNetworkConnectionCopyUserPreferences		(
						CFDictionaryRef				  __nullable	selectionOptions,
						CFStringRef		__nonnull	* __nullable	serviceID,
						CFDictionaryRef		__nonnull	* __nullable	userOptions
						)			__OSX_AVAILABLE_STARTING(__MAC_10_3,__IPHONE_NA) {
    STUB();
	return 0;
}

SCNetworkConnectionRef SCNetworkConnectionCreateWithServiceID(CFAllocatorRef allocator, CFStringRef serviceID, SCNetworkConnectionCallBack cb, SCNetworkConnectionContext* ctxt)
{
    STUB();
	return NULL;
}

CFTypeID SCNetworkReachabilityGetTypeID(void)
{
    STUB();
	return 0;
}

Boolean SCNetworkReachabilityScheduleWithRunLoop(SCNetworkReachabilityRef ref, CFRunLoopRef rl, CFStringRef rlMode)
{
    STUB();
	return 0;
}

Boolean SCNetworkReachabilityUnscheduleFromRunLoop(SCNetworkReachabilityRef ref, CFRunLoopRef rl, CFStringRef rlMode)
{
    STUB();
	return 0;
}

Boolean SCNetworkReachabilitySetCallback(SCNetworkReachabilityRef target, SCNetworkReachabilityCallBack cb, SCNetworkReachabilityContext* ctxt)
{
    STUB();
	return 0;
}

Boolean SCNetworkReachabilityGetFlags(SCNetworkReachabilityRef target, SCNetworkReachabilityFlags* flags)
{
    STUB();
	return 0;
}

SCNetworkReachabilityRef SCNetworkReachabilityCreateWithName(CFAllocatorRef allocator, const char* nodeName)
{
    STUB();
	return NULL;
}

SCNetworkReachabilityRef SCNetworkReachabilityCreateWithAddressPair(CFAllocatorRef allocator, const struct sockaddr* localAddress, const struct sockaddr* remoteAddress)
{
    STUB();
	return NULL;
}

SCNetworkReachabilityRef SCNetworkReachabilityCreateWithAddress(CFAllocatorRef allocator, const struct sockaddr* remoteAddress)
{
    STUB();
	return NULL;
}

CFStringRef SCDynamicStoreKeyCreateNetworkGlobalEntity(CFAllocatorRef allocator, CFStringRef domain, CFStringRef entity)
{
	STUB();
	return NULL;
}

CFPropertyListRef SCDynamicStoreCopyValue(SCDynamicStoreRef store, CFStringRef key)
{
	STUB();
	return NULL;
}

SCDynamicStoreRef SCDynamicStoreCreate(CFAllocatorRef allocator, CFStringRef name, SCDynamicStoreCallBack callout, SCDynamicStoreContext *context)
{
	STUB();
	return NULL;
}

SCDynamicStoreRef __nullable SCDynamicStoreCreateWithOptions(CFAllocatorRef __nullable allocator, CFStringRef name, CFDictionaryRef __nullable storeOptions, SCDynamicStoreCallBack __nullable callout, SCDynamicStoreContext* __nullable context)
{
    STUB();
	return NULL;
};

CFStringRef SCDynamicStoreKeyCreate(CFAllocatorRef allocator, CFStringRef fmt, ...)
{
	STUB();
	return NULL;
}

Boolean SCDynamicStoreSetDispatchQueue(SCDynamicStoreRef store, dispatch_queue_t queue)
{
	STUB();
	return FALSE;
}

Boolean SCDynamicStoreSetNotificationKeys(SCDynamicStoreRef store, CFArrayRef __nullable keys, CFArrayRef __nullable patterns) {
	STUB();
	return FALSE;
}

CFStringRef SCDynamicStoreKeyCreateComputerName(CFAllocatorRef allocator) {
	STUB();
	return NULL;
};

Boolean SCPreferencesSetComputerName(SCPreferencesRef	prefs, CFStringRef __nullable	name, CFStringEncoding	nameEncoding) {
	STUB();
	return FALSE;
};

Boolean SCPreferencesSetLocalHostName(SCPreferencesRef	prefs, CFStringRef __nullable	name) {
	STUB();
	return FALSE;
};

CFStringRef SCDynamicStoreKeyCreateHostNames(CFAllocatorRef allocator) {
	STUB();
	return NULL;
};

CFStringRef SCDynamicStoreKeyCreateNetworkInterfaceEntity(CFAllocatorRef allocator, CFStringRef domain, CFStringRef ifname, CFStringRef entity) {
	STUB();
	return NULL;
};

/*
 * SCNetworkInterface
 * ------------------
 * The three entry points DVTInstrumentsFoundation binds eagerly, plus the type
 * ID this family needs to hand out real objects.
 *
 * WHY THIS IS NOT A STUB. The interface objects this tree can honestly hand out
 * are the interfaces the guest's kernel reports, so SCNetworkInterfaceCopyAll()
 * enumerates them with getifaddrs(3) rather than inventing a list. Inside a
 * prefix that is not a host-only nicety: libsystem_info's getifaddrs() asks the
 * kernel through sysctl(NET_RT_IFLIST), which Darling's libsystem_kernel
 * emulation implements (src/external/xnu/darling/src/libsystem_kernel/
 * emulation/src/xnu_syscall/bsd/helper/misc/sysctl_net.c, do_iflist) by reading
 * the host's SIOCGIFCONF, so the names and link-layer addresses returned here
 * are the guest's own, measured interface list.
 *
 * THE MEASURED CONSUMER (DVTInstrumentsFoundation, x86_64) enumerates the array
 * with -countByEnumeratingWithState:objects:count:, retains each element with
 * objc_retain (which is why these must be real CF objects and not bare
 * CFStrings), asks SCNetworkInterfaceGetBSDName and
 * SCNetworkInterfaceGetLocalizedDisplayName for each, and only when BOTH strings
 * have a non-zero -length stores setObject:<displayName> forKey:<bsdName> in a
 * dictionary. A NULL return is therefore a handled outcome from both getters,
 * and it is the honest one wherever this tree has no data: a fabricated name
 * would be written into that dictionary as fact.
 *
 * THE ONE DISPLAY NAME THAT IS EVIDENCE-BACKED. Measured in this prefix (a guest
 * probe, 2026-10-12): getifaddrs() returns 10 records -- 5 interfaces, each with
 * an AF_LINK and an AF_INET record -- named lo, eth0, virbr0, tailscale0, tun0,
 * with real link-layer addresses (the emulated NET_RT_IFLIST record leaves
 * sdl_type and ifm_flags zero, and nothing else in the guest reports an
 * interface's hardware type), so for a normal interface the localized display
 * name is genuinely not available and stays NULL. The loopback interface is the
 * exception: its measured AF_INET address is 127.0.0.1, which is proof of what it
 * is, and Apple's own non-localized name for that interface type is
 * CFSTR("Loopback") (kSCNetworkInterfaceTypeLoopback, SCNetworkInterface.c:184).
 * (The same probe showed ioctl(SIOCGIFHWADDR) reaching the host and returning a
 * Linux-layout ifreq -- sa_family ARPHRD_ETHER at byte 0 -- but that is a foreign
 * ABI read out of a Darwin struct, so it is deliberately not used here.)
 */

typedef struct __SCNetworkInterface {
	CFRuntimeBase		cf_base;
	CFStringRef		bsdName;	/* owned; the kernel's name for the interface */
	CFStringRef		displayName;	/* owned; NULL when not available */
} __SCNetworkInterface;

static CFTypeID		__kSCNetworkInterfaceTypeID = _kCFRuntimeNotATypeID;
static pthread_once_t	__scNetworkInterfaceOnce = PTHREAD_ONCE_INIT;

static void
__SCNetworkInterfaceFinalize(CFTypeRef cf)
{
	__SCNetworkInterface *interface = (__SCNetworkInterface *)(void *)cf;

	if (interface->bsdName != NULL) {
		CFRelease(interface->bsdName);
		interface->bsdName = NULL;
	}
	if (interface->displayName != NULL) {
		CFRelease(interface->displayName);
		interface->displayName = NULL;
	}
}

static CFStringRef
__SCNetworkInterfaceCopyDebugDesc(CFTypeRef cf)
{
	__SCNetworkInterface *interface = (__SCNetworkInterface *)(void *)cf;

	return CFStringCreateWithFormat(CFGetAllocator(cf), NULL,
					CFSTR("<SCNetworkInterface %p>{%@}"),
					cf, interface->bsdName);
}

static const CFRuntimeClass __SCNetworkInterfaceClass = {
	0,					/* version */
	"SCNetworkInterface",			/* className */
	NULL,					/* init */
	NULL,					/* copy */
	__SCNetworkInterfaceFinalize,		/* finalize */
	NULL,					/* equal */
	NULL,					/* hash */
	NULL,					/* copyFormattingDesc */
	__SCNetworkInterfaceCopyDebugDesc	/* copyDebugDesc */
};

static void
__SCNetworkInterfaceRegister(void)
{
	__kSCNetworkInterfaceTypeID = _CFRuntimeRegisterClass(&__SCNetworkInterfaceClass);
}

CFTypeID
SCNetworkInterfaceGetTypeID(void)
{
	pthread_once(&__scNetworkInterfaceOnce, __SCNetworkInterfaceRegister);

	return __kSCNetworkInterfaceTypeID;
}

static __SCNetworkInterface *
__SCNetworkInterfaceCreate(CFAllocatorRef allocator, CFStringRef bsdName)
{
	__SCNetworkInterface	*interface;
	CFIndex			size;

	size = (CFIndex)(sizeof(__SCNetworkInterface) - sizeof(CFRuntimeBase));
	interface = (__SCNetworkInterface *)_CFRuntimeCreateInstance(allocator,
								     SCNetworkInterfaceGetTypeID(),
								     size, NULL);
	if (interface == NULL) {
		return NULL;
	}
	interface->bsdName = CFStringCreateCopy(allocator, bsdName);
	interface->displayName = NULL;

	return interface;
}

static Boolean
__SCNetworkInterfaceIsLoopback(struct ifaddrs *ifa)
{
	struct sockaddr_in	*sin;

	if ((ifa->ifa_addr == NULL) || (ifa->ifa_addr->sa_family != AF_INET)) {
		return FALSE;
	}
	sin = (struct sockaddr_in *)(void *)ifa->ifa_addr;
	return ((ntohl(sin->sin_addr.s_addr) >> 24) == 127);
}

CFArrayRef /* of SCNetworkInterfaceRef's */
SCNetworkInterfaceCopyAll(void)
{
	struct ifaddrs		*interfaceList = NULL;
	struct ifaddrs		*ifa;
	CFMutableArrayRef	interfaces;
	CFMutableDictionaryRef	byName;

	if (getifaddrs(&interfaceList) != 0) {
		/* documented failure: no interface list is available */
		return NULL;
	}

	interfaces = CFArrayCreateMutable(NULL, 0, &kCFTypeArrayCallBacks);
	byName = CFDictionaryCreateMutable(NULL, 0,
					   &kCFTypeDictionaryKeyCallBacks,
					   &kCFTypeDictionaryValueCallBacks);
	if ((interfaces == NULL) || (byName == NULL)) {
		if (interfaces != NULL) CFRelease(interfaces);
		if (byName != NULL) CFRelease(byName);
		freeifaddrs(interfaceList);
		return NULL;
	}

	for (ifa = interfaceList; ifa != NULL; ifa = ifa->ifa_next) {
		CFStringRef		name;
		__SCNetworkInterface	*interface;

		if (ifa->ifa_name == NULL) {
			continue;
		}
		name = CFStringCreateWithCString(NULL, ifa->ifa_name,
						 kCFStringEncodingUTF8);
		if (name == NULL) {
			continue;
		}

		/* one object per interface name, whatever address family this
		 * record carries */
		interface = (__SCNetworkInterface *)CFDictionaryGetValue(byName, name);
		if (interface == NULL) {
			interface = __SCNetworkInterfaceCreate(NULL, name);
			if (interface != NULL) {
				CFArrayAppendValue(interfaces, interface);
				CFDictionarySetValue(byName, name, interface);
				CFRelease(interface);
			}
		}

		if ((interface != NULL) && (interface->displayName == NULL) &&
		    __SCNetworkInterfaceIsLoopback(ifa)) {
			interface->displayName = (CFStringRef)CFRetain(CFSTR("Loopback"));
		}

		CFRelease(name);
	}

	freeifaddrs(interfaceList);
	CFRelease(byName);

	return interfaces;
}

CFStringRef
SCNetworkInterfaceGetBSDName(SCNetworkInterfaceRef interface)
{
	if ((interface == NULL) ||
	    (CFGetTypeID((CFTypeRef)interface) != SCNetworkInterfaceGetTypeID())) {
		return NULL;
	}

	return interface->bsdName;
}

CFStringRef
SCNetworkInterfaceGetLocalizedDisplayName(SCNetworkInterfaceRef interface)
{
	if ((interface == NULL) ||
	    (CFGetTypeID((CFTypeRef)interface) != SCNetworkInterfaceGetTypeID())) {
		return NULL;
	}

	/* NULL when this tree has no display name for the interface */
	return interface->displayName;
}
