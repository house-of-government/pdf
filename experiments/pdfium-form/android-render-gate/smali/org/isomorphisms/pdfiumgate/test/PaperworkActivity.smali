.class public final Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;
.super Landroid/app/Activity;
.implements Landroid/view/View$OnClickListener;

.field private openButton:Landroid/widget/Button;
.field private status:Landroid/widget/TextView;
.field private page:Landroid/widget/ImageView;

.method public constructor <init>()V
    .locals 0
    invoke-direct {p0}, Landroid/app/Activity;-><init>()V
    return-void
.end method

.method protected onCreate(Landroid/os/Bundle;)V
    .locals 5
    invoke-super {p0, p1}, Landroid/app/Activity;->onCreate(Landroid/os/Bundle;)V

    new-instance v0, Landroid/widget/LinearLayout;
    invoke-direct {v0, p0}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->setOrientation(I)V

    new-instance v1, Landroid/widget/Button;
    invoke-direct {v1, p0}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V
    const-string v2, "Open PDF"
    invoke-virtual {v1, v2}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V
    invoke-virtual {v1, p0}, Landroid/widget/Button;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    iput-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->openButton:Landroid/widget/Button;
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->addView(Landroid/view/View;)V

    new-instance v1, Landroid/widget/TextView;
    invoke-direct {v1, p0}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    iput-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->status:Landroid/widget/TextView;
    const/4 v2, 0x1
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setAccessibilityLiveRegion(I)V
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->addView(Landroid/view/View;)V

    new-instance v1, Landroid/widget/ImageView;
    invoke-direct {v1, p0}, Landroid/widget/ImageView;-><init>(Landroid/content/Context;)V
    sget-object v2, Landroid/widget/ImageView$ScaleType;->FIT_CENTER:Landroid/widget/ImageView$ScaleType;
    invoke-virtual {v1, v2}, Landroid/widget/ImageView;->setScaleType(Landroid/widget/ImageView$ScaleType;)V
    const-string v2, "PDF first-page preview"
    invoke-virtual {v1, v2}, Landroid/widget/ImageView;->setContentDescription(Ljava/lang/CharSequence;)V
    iput-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->page:Landroid/widget/ImageView;
    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -0x1
    const/4 v4, 0x0
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/high16 v3, 0x3f800000    # 1.0f
    iput v3, v2, Landroid/widget/LinearLayout$LayoutParams;->weight:F
    invoke-virtual {v0, v1, v2}, Landroid/widget/LinearLayout;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    invoke-virtual {p0, v0}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->setContentView(Landroid/view/View;)V
    return-void
.end method

.method public onClick(Landroid/view/View;)V
    .locals 2
    new-instance v0, Landroid/content/Intent;
    const-string v1, "android.intent.action.OPEN_DOCUMENT"
    invoke-direct {v0, v1}, Landroid/content/Intent;-><init>(Ljava/lang/String;)V
    const-string v1, "android.intent.category.OPENABLE"
    invoke-virtual {v0, v1}, Landroid/content/Intent;->addCategory(Ljava/lang/String;)Landroid/content/Intent;
    const-string v1, "application/pdf"
    invoke-virtual {v0, v1}, Landroid/content/Intent;->setType(Ljava/lang/String;)Landroid/content/Intent;
    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/content/Intent;->addFlags(I)Landroid/content/Intent;
    :try_start
    invoke-virtual {p0, v0, v1}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->startActivityForResult(Landroid/content/Intent;I)V
    :try_end
    .catch Landroid/content/ActivityNotFoundException; {:try_start .. :try_end} :picker_missing
    return-void

    :picker_missing
    move-exception v0
    const-string v0, "Android document picker unavailable."
    iget-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->status:Landroid/widget/TextView;
    invoke-virtual {v1, v0}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    return-void
.end method

.method protected onActivityResult(IILandroid/content/Intent;)V
    .locals 3
    invoke-super {p0, p1, p2, p3}, Landroid/app/Activity;->onActivityResult(IILandroid/content/Intent;)V
    const/4 v0, 0x1
    if-ne p1, v0, :done
    const/4 v0, -0x1
    if-ne p2, v0, :done
    if-eqz p3, :done
    invoke-virtual {p3}, Landroid/content/Intent;->getData()Landroid/net/Uri;
    move-result-object v0
    if-eqz v0, :done

    iget-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->status:Landroid/widget/TextView;
    const-string v2, "Opening PDF…"
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    iget-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->openButton:Landroid/widget/Button;
    const/4 v2, 0x0
    invoke-virtual {v1, v2}, Landroid/widget/Button;->setEnabled(Z)V

    new-instance v1, Lorg/isomorphisms/pdfiumgate/test/OpenTask;
    invoke-direct {v1, p0, v0}, Lorg/isomorphisms/pdfiumgate/test/OpenTask;-><init>(Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;Landroid/net/Uri;)V
    new-instance v0, Ljava/lang/Thread;
    invoke-direct {v0, v1}, Ljava/lang/Thread;-><init>(Ljava/lang/Runnable;)V
    invoke-virtual {v0}, Ljava/lang/Thread;->start()V

    :done
    return-void
.end method

.method showResult(ILandroid/graphics/Bitmap;)V
    .locals 2
    invoke-virtual {p0}, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->isDestroyed()Z
    move-result v0
    if-nez v0, :done

    iget-object v0, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->openButton:Landroid/widget/Button;
    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/widget/Button;->setEnabled(Z)V
    packed-switch p1, :messages
    const-string v0, "Could not render the first page."
    goto :report

    :success
    iget-object v0, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->page:Landroid/widget/ImageView;
    invoke-virtual {v0, p2}, Landroid/widget/ImageView;->setImageBitmap(Landroid/graphics/Bitmap;)V
    const-string v0, "Page 1"
    goto :report

    :provider
    const-string v0, "Could not read this file. Try a copy saved on the phone."
    goto :report

    :size
    const-string v0, "Choose a nonempty PDF up to 64 MiB."
    goto :report

    :format
    const-string v0, "Could not open this PDF."
    goto :report

    :password
    const-string v0, "This PDF requires a password."
    :report
    iget-object v1, p0, Lorg/isomorphisms/pdfiumgate/test/PaperworkActivity;->status:Landroid/widget/TextView;
    invoke-virtual {v1, v0}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    :done
    return-void

    :messages
    .packed-switch 0x0
        :success
        :provider
        :size
        :format
        :password
    .end packed-switch
.end method
