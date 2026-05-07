# ~/.bashrc for course remote server

# If not running interactively, don't do anything
case $- in
    *i*) ;;
      *) return ;;
esac

# history settings
HISTCONTROL=ignoreboth
HISTSIZE=3000
HISTFILESIZE=6000
shopt -s histappend
shopt -s checkwinsize

# lesspipe, if available
[ -x /usr/bin/lesspipe ] && eval "$(SHELL=/bin/sh lesspipe)"

# debian chroot prompt support
if [ -z "${debian_chroot:-}" ] && [ -r /etc/debian_chroot ]; then
    debian_chroot=$(cat /etc/debian_chroot)
fi

# color support
case "$TERM" in
    xterm-color|*-256color) color_prompt=yes ;;
esac

if [ "$color_prompt" = yes ]; then
    BASE_PS1='${debian_chroot:+($debian_chroot)}\[\033[01;32m\]\u@\h\[\033[00m\]:\[\033[01;34m\]\w\[\033[00m\]'
else
    BASE_PS1='${debian_chroot:+($debian_chroot)}\u@\h:\w'
fi
unset color_prompt

# terminal title
case "$TERM" in
xterm*|rxvt*)
    TITLE_PS1="\[\e]0;${debian_chroot:+($debian_chroot)}\u@\h: \w\a\]"
    ;;
*)
    TITLE_PS1=""
    ;;
esac

# ls / grep color
if [ -x /usr/bin/dircolors ]; then
    test -r ~/.dircolors && eval "$(dircolors -b ~/.dircolors)" || eval "$(dircolors -b)"
    alias ls='ls --color=auto'
    alias grep='grep --color=auto'
    alias fgrep='fgrep --color=auto'
    alias egrep='egrep --color=auto'
fi

# common aliases
alias ll='ls -alF'
alias la='ls -A'
alias l='ls -CF'
alias c='clear'

# git aliases
alias gs='git status'
alias ga='git add .'
alias gc='git commit -m'
alias gp='git push'
alias gl='git log --oneline --graph --decorate'
alias gd='git diff'
alias gco='git checkout'
alias gb='git branch'

# grep alias, avoid conflicting with git push
alias gr='grep -rh --color=auto'

# bash settings
alias reload='source ~/.bashrc'
alias modify='nano ~/.bashrc'

# course project aliases
alias mos='cd ~/24371385'
alias nos='cd ~/oskernel2026-nos'
alias proj='cd ~/oskernel2026-nos'

# load custom aliases if exists
if [ -f ~/.bash_aliases ]; then
    . ~/.bash_aliases
fi

# bash completion, if available
if ! shopt -oq posix; then
    if [ -f /usr/share/bash-completion/bash_completion ]; then
        . /usr/share/bash-completion/bash_completion
    elif [ -f /etc/bash_completion ]; then
        . /etc/bash_completion
    fi
fi

# show current Git branch in prompt
git_branch_prompt() {
    local branch
    branch=$(git branch --show-current 2>/dev/null)
    if [ -n "$branch" ]; then
        printf " (%s)" "$branch"
    fi
}

# final prompt
export PS1="${TITLE_PS1}${BASE_PS1}\[\e[01;33m\]\$(git_branch_prompt)\[\e[00m\]\$ "
