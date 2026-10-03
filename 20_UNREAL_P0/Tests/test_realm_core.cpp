#include "../Source/ReinoDigitalP0/Core/RealmCore.h"
#include <cassert>
#include <iostream>

using namespace Reino::Core;

int main()
{
    assert(IsValidTransition(ESessionState::Absent, ESessionState::Discovered));
    assert(IsValidTransition(ESessionState::Discovered, ESessionState::Invited));
    assert(IsValidTransition(ESessionState::Invited, ESessionState::Authenticating));
    assert(IsValidTransition(ESessionState::Authenticating, ESessionState::Authorized));
    assert(IsValidTransition(ESessionState::Authorized, ESessionState::Established));
    assert(IsValidTransition(ESessionState::Established, ESessionState::Active));
    assert(!IsValidTransition(ESessionState::Revoked, ESessionState::Active));

    Capability Cap;
    Cap.SubjectId = "player-b";
    Cap.Scopes = {"experience.play"};
    Cap.ExpiresUnix = 2000;
    assert(HasScope(Cap, "experience.play"));
    assert(!HasScope(Cap, "realm.admin"));
    assert(IsCapabilityUsable(Cap, 1000));
    assert(!IsCapabilityUsable(Cap, 2500));

    RealmState State;
    State.RealmId = "REALM-TEST";
    State.ExperienceId = "Arena-01";
    const auto Before = NonCryptographicDigest64(CanonicalEncode(State));
    assert(State.Revision == 0);
    ApplyPulse(State, "OWNER");
    assert(State.Revision == 1);
    const auto After = NonCryptographicDigest64(CanonicalEncode(State));
    assert(Before != After);

    std::cout << "REINO DIGITAL P0 core tests: PASS\n";
    std::cout << "revision=" << State.Revision << "\n";
    std::cout << "digest_before=" << Before << "\n";
    std::cout << "digest_after=" << After << "\n";
    return 0;
}
