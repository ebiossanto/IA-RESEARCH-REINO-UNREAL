#include "RealmCore.h"

namespace Reino::Core
{
    bool IsValidTransition(ESessionState From, ESessionState To)
    {
        switch (From)
        {
        case ESessionState::Absent:          return To == ESessionState::Discovered;
        case ESessionState::Discovered:      return To == ESessionState::Invited || To == ESessionState::Rejected;
        case ESessionState::Invited:         return To == ESessionState::Authenticating || To == ESessionState::Expired;
        case ESessionState::Authenticating:  return To == ESessionState::Authorized || To == ESessionState::Rejected;
        case ESessionState::Authorized:      return To == ESessionState::Established || To == ESessionState::Revoked;
        case ESessionState::Established:     return To == ESessionState::Active || To == ESessionState::Closing;
        case ESessionState::Active:          return To == ESessionState::Degraded || To == ESessionState::Closing;
        case ESessionState::Degraded:        return To == ESessionState::Active || To == ESessionState::Closing;
        case ESessionState::Closing:         return To == ESessionState::Closed;
        default: return false;
        }
    }

    bool HasScope(const Capability& CapabilityValue, const std::string& Scope)
    {
        for (const auto& Item : CapabilityValue.Scopes)
        {
            if (Item == Scope) return true;
        }
        return false;
    }

    bool IsCapabilityUsable(const Capability& CapabilityValue, int64_t NowUnix)
    {
        return !CapabilityValue.Revoked && CapabilityValue.ExpiresUnix > NowUnix && !CapabilityValue.Scopes.empty();
    }

    std::string CanonicalEncode(const RealmState& State)
    {
        return "realm=" + State.RealmId +
               ";experience=" + State.ExperienceId +
               ";revision=" + std::to_string(State.Revision) +
               ";nodes=" + std::to_string(State.NodeCount) +
               ";last_event=" + State.LastEvent;
    }

    uint64_t NonCryptographicDigest64(const std::string& Bytes)
    {
        // FNV-1a 64: deterministic fingerprint only. This is NOT a security primitive.
        uint64_t Hash = 14695981039346656037ull;
        for (const unsigned char C : Bytes)
        {
            Hash ^= static_cast<uint64_t>(C);
            Hash *= 1099511628211ull;
        }
        return Hash;
    }

    bool ApplyPulse(RealmState& State, const std::string& ActorId)
    {
        ++State.Revision;
        State.LastEvent = "PULSE_BY_" + ActorId;
        return true;
    }
}
