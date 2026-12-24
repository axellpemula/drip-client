.class public Lcom/drip/client/Loader;
.super @SUPER@

.method public constructor <init>()V
    .registers 1
    invoke-direct {p0}, @SUPER@-><init>()V
    return-void
.end method

.method static constructor <clinit>()V
    .registers 1
    const-string v0, "anogs"
    invoke-static {v0}, Ljava/lang/System;->loadLibrary(Ljava/lang/String;)V
    return-void
.end method
