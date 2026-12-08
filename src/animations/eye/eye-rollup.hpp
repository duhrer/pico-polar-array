#ifndef _ANIMATIONS_EYE_ROLLUP_
#define _ANIMATIONS_EYE_ROLLUP_

#include "../../animation.hpp"

#include "eye-open.hpp"
#include "eye-saccade.hpp"
#include "eye-close.hpp"

class EyeRollupAnimation : public RollupOnceAnimation {
    private:
        EyeCloseAnimation eye_close_animation = EyeCloseAnimation();
        EyeSaccadeAnimation eye_saccade_animation = EyeSaccadeAnimation();
        EyeOpenAnimation eye_open_animation = EyeOpenAnimation();
    
    public:
        EyeRollupAnimation() {
            isEphemeral = true;

            addAnimation(&eye_close_animation);
            addAnimation(&eye_saccade_animation);
            addAnimation(&eye_open_animation);
        }
};


#endif /* _ANIMATIONS_EYE_ROLLUP_ */
