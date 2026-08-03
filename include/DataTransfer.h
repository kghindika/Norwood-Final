#ifndef DataTransfer_h
#define DataTransfer_h

class DataTransfer
{

private:
    String e="0", id, sn, aw, dw, nw, bx="0", rp, md="0",or_="0", mode, vt;
    /*
        e - Card number#
        id - Rfid uid*
        sn - Bluetooth module serial number#
        aw - gross weight#
        dw - deduction weight(1-5)#
        nw - net weight (gross weight - deduction weight)#
        bx - box count#
        rp - round up value#
        md - 0 for crane scales, 1 for factory scales#
        or - 0 for original(org), 1 for MPL#
        mode - deduction mode(1-3) #
        vt - battery voltage

    */

public:
    void set_e(String e)
    {
        this->e = e;
    }

    void set_id(String id)
    {
        this->id = id;
    }

    void set_sn(String sn)
    {
        this->sn = sn;
    }

    void set_aw(String aw)
    {
        this->aw = aw;
    }

    void set_dw(String dw)
    {
        this->dw = dw;
    }

    void set_nw(String nw)
    {
        this->nw = nw;
    }

    void set_bx(String bx)
    {
        this->bx = bx;
    }

    void set_rp(String rp)
    {
        this->rp = rp;
    }

    void set_md(String md)
    {
        this->md = md;
    }

    void set_or_(String or_)
    {
        this->or_ = or_;
    }

    void set_mode(String mode)
    {
        this->mode = mode;
    }

    void set_vt(String vt)
    {
        this->vt = vt;
    }

    String get_e()
    {
        return this->e;
    }

    String get_id()
    {
        return this->id;
    }

    String get_sn()
    {
        return this->sn;
    }

    String get_aw()
    {
        return this->aw;
    }

    String get_dw()
    {
        return this->dw;
    }

    String get_nw()
    {
        return this->nw;
    }

    String get_bx()
    {
        return this->bx;
    }

    String get_rp()
    {
        return this->rp;
    }

    String get_md()
    {
        return this->md;
    }

    String get_or_()
    {
        return this->or_;
    }

    String get_mode()
    {
        return this->mode;
    }

    String get_vt()
    {
        return this->vt;
    }
};

#endif