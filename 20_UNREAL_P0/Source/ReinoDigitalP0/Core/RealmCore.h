#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Reino::Core
{
    enum class ESessionState : uint8_t
    {
        Absent,
        Discovered,
        Invited,
        Authenticating,
        Authorized,
        Established,
        Active,
        Degraded,
        Closing,
        Closed,
        Rejected,
        Revoked,
        Expired
    };

    struct RealmState
    {
        std::string RealmId;
        std::string ExperienceId;
        uint64_t Revision = 0;
        uint32_t NodeCount = 1;
        std::string LastEvent = "BOOT";
    };

    struct Invite
    {
        std::string Code;
        std::string Scope = "experience.play";
        int64_t ExpiresUnix = 0;
        bool Used = false;
    };

    struct Capability
    {
        std::string SubjectId;
        std::vector<std::string> Scopes;
        int64_t ExpiresUnix = 0;
        bool Revoked = false;
    };

    bool IsValidTransition(ESessionState From, ESessionState To);
    bool HasScope(const Capability& CapabilityValue, const std::string& Scope);
    bool IsCapabilityUsable(const Capability& CapabilityValue, int64_t NowUnix);

    std::string CanonicalEncode(const RealmState& State);
    uint64_t NonCryptographicDigest64(const std::string& Bytes);

    bool ApplyPulse(RealmState& State, const std::string& ActorId);
}
