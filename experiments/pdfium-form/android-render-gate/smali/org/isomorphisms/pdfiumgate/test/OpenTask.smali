.class final Lorg/isomorphisms/pdfiumgate/test/OpenTask;
.super Ljava/lang/Object;
.implements Ljava/lang/Runnable;

.field private final activity:Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;
.field private final uri:Landroid/net/Uri;
.field private ready:Z
.field private status:I
.field private bitmap:Landroid/graphics/Bitmap;

.method constructor <init>(Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;Landroid/net/Uri;)V
    .locals 0
    invoke-direct {p0}, Ljava/lang/Object;-><init>()V
    iput-object p1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->activity:Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;
    iput-object p2, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->uri:Landroid/net/Uri;
    return-void
.end method

.method private static native render(IJJLandroid/graphics/Bitmap;)I
.end method

.method public run()V
    .locals 3
    iget-object v0, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->activity:Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;
    iget-boolean v1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->ready:Z
    if-eqz v1, :worker
    iget v1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->status:I
    iget-object v2, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->bitmap:Landroid/graphics/Bitmap;
    invoke-virtual {v0, v1, v2}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->showResult(ILandroid/graphics/Bitmap;)V
    return-void

    :worker
    :load_start
    const-string v1, "pdfium_gate"
    invoke-static {v1}, Ljava/lang/System;->loadLibrary(Ljava/lang/String;)V
    :load_end
    .catch Ljava/lang/UnsatisfiedLinkError; {:load_start .. :load_end} :load_error
    invoke-direct {p0}, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->openPdf()I
    move-result v1
    goto :post_result
    :load_error
    move-exception v1
    const/4 v1, 0x5
    :post_result
    iput v1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->status:I
    const/4 v1, 0x1
    iput-boolean v1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->ready:Z
    invoke-virtual {v0, p0}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->runOnUiThread(Ljava/lang/Runnable;)V
    return-void
.end method

.method private openPdf()I
    .locals 8
    # Keep the provider descriptor alive until native rendering returns.
    const/4 v6, 0x0
    const/4 v7, 0x1
    :try_start
    iget-object v0, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->activity:Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;
    invoke-virtual {v0}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->getContentResolver()Landroid/content/ContentResolver;
    move-result-object v0
    iget-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->uri:Landroid/net/Uri;
    const-string v2, "r"
    invoke-virtual {v0, v1, v2}, Landroid/content/ContentResolver;->openAssetFileDescriptor(Landroid/net/Uri;Ljava/lang/String;)Landroid/content/res/AssetFileDescriptor;
    move-result-object v6
    if-eqz v6, :finished_open

    const/16 v0, 0x2d0    # 720 pixels
    const/16 v1, 0x400    # 1024 pixels
    sget-object v2, Landroid/graphics/Bitmap$Config;->ARGB_8888:Landroid/graphics/Bitmap$Config;
    invoke-static {v0, v1, v2}, Landroid/graphics/Bitmap;->createBitmap(IILandroid/graphics/Bitmap$Config;)Landroid/graphics/Bitmap;
    move-result-object v5

    invoke-virtual {v6}, Landroid/content/res/AssetFileDescriptor;->getParcelFileDescriptor()Landroid/os/ParcelFileDescriptor;
    move-result-object v0
    invoke-virtual {v0}, Landroid/os/ParcelFileDescriptor;->getFd()I
    move-result v0
    invoke-virtual {v6}, Landroid/content/res/AssetFileDescriptor;->getStartOffset()J
    move-result-wide v1
    invoke-virtual {v6}, Landroid/content/res/AssetFileDescriptor;->getDeclaredLength()J
    move-result-wide v3
    invoke-static/range {v0 .. v5}, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->render(IJJLandroid/graphics/Bitmap;)I
    move-result v7
    if-nez v7, :finished_open
    iput-object v5, p0, Lorg/isomorphisms/pdfiumgate/test/OpenTask;->bitmap:Landroid/graphics/Bitmap;

    :finished_open
    :try_end
    .catch Ljava/io/IOException; {:try_start .. :try_end} :provider_error
    .catch Ljava/lang/SecurityException; {:try_start .. :try_end} :provider_error
    .catch Ljava/lang/IllegalStateException; {:try_start .. :try_end} :provider_error
    .catch Ljava/lang/OutOfMemoryError; {:try_start .. :try_end} :render_error
    goto :close

    :provider_error
    move-exception v0
    const/4 v7, 0x1
    goto :close

    :render_error
    move-exception v0
    const/4 v7, 0x5

    :close
    if-eqz v6, :done
    :close_start
    invoke-virtual {v6}, Landroid/content/res/AssetFileDescriptor;->close()V
    :close_end
    .catch Ljava/io/IOException; {:close_start .. :close_end} :close_error
    goto :done

    :close_error
    move-exception v0
    :done
    return v7
.end method
