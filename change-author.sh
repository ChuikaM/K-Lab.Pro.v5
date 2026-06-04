#!/bin/sh

FILTER_BRANCH_SQUELCH_WARNING=1 git filter-branch -f --env-filter '
OLD_NAME="ChukaM"
NEW_NAME="h"

if [ "$GIT_AUTHOR_NAME" = "$OLD_NAME" ]; then
    export GIT_AUTHOR_NAME="$NEW_NAME"
fi
if [ "$GIT_COMMITTER_NAME" = "$OLD_NAME" ]; then
    export GIT_COMMITTER_NAME="$NEW_NAME"
fi
' --tag-name-filter cat -- --branches --tags
